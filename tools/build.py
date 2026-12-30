#!/usr/bin/env python3
"""Build build/SLUS_209.98 from src/ and the split of your own executable, then check its SHA-1.

    python3 tools/build.py [--no-split] [--update-functions]

splat disassembles orig/SLUS_209.98 into asm/ and build/ (both ignored by git). Files listed as `c`
in config/splat.yaml are compiled from src/ in place of their disassembly. --no-split reuses the last
split. --update-functions rewrites config/functions.csv, only after the SHA-1 check has passed.
"""
import csv
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import verify

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
TOOLS = ROOT / "toolchain"
BINUTILS = TOOLS / "binutils/mips-ps2-decompals-"
MWCC = TOOLS / "mwcps2-3.0.1b95-040309/mwccps2.exe"
CFLAGS = ["-O3,p", "-nostdinc", "-Iinclude"]
ASFLAGS = ["-EL", "-march=r5900", "-mabi=eabi", "-G0", "-no-pad-sections", "-Ibuild/include"]

VRAM, ENTRY, BSS_END, GP = 0x00100000, 0x00100008, 0x00587080, 0x0042F8F0
IMAGE_OFFSET, IMAGE_SIZE = 0x80, 0x327E80
# Address ranges by compiler style: GCC saves $s registers with sd, Metrowerks with sq. Edges are inferred.
LIBRARY = [(0x00100000, 0x0012CCB0), (0x0014F9B0, 0x001A6690)]


def run(*args) -> None:
    p = subprocess.run([str(a) for a in args], cwd=ROOT, capture_output=True, text=True, errors="replace")
    if p.returncode:
        sys.exit(f"{Path(str(args[0])).name} failed:\n{p.stdout}{p.stderr}")


def make_elf(image: bytes) -> bytes:
    """Wrap the image the way the original linker did: headers, image, names, comment, reginfo, sections."""
    names = b"\0.shstrtab\0.strtab\0.symtab\0.comment\0.reginfo\0"
    comment = b"MW MIPS C Compiler (2.4.1.01)\0PlayStation2\0"
    reginfo = struct.pack("<6I", 0xF7FFFFFE, 0, 0xFFFFFFFF, 0, 0, GP)
    end = IMAGE_OFFSET + len(image)
    comment_at = end + len(names)
    reginfo_at = comment_at + len(comment)
    head = b"\x7fELF\1\1\1".ljust(16, b"\0") + struct.pack(
        "<HHIIIIIHHHHHH", 2, 8, 1, ENTRY, 52, reginfo_at + len(reginfo), 0x20924000, 52, 32, 2, 40, 8, 1)
    head += struct.pack("<8I", 1, IMAGE_OFFSET, VRAM, VRAM, len(image), BSS_END - VRAM, 7, 0x80)
    head += struct.pack("<8I", 1, end, BSS_END, BSS_END, 0, 0, 6, 0x10)

    def name(n: str) -> int:
        return names.index(n.encode() + b"\0")

    sections = [
        (0,) * 10,
        (name(".shstrtab"), 3, 0, 0, end, len(names), 0, 0, 1, 1),
        (name(".strtab"), 3, 0, 0, 0, 0, 0, 0, 1, 1),
        (name(".symtab"), 2, 0, 0, 0, 0, 2, 0, 1, 16),
        (0, 1, 7, VRAM, IMAGE_OFFSET, len(image), 0, 0, 0x80, 1),
        (0, 1, 3, BSS_END, end, 0, 0, 0, 0x10, 1),
        (name(".comment"), 1, 0, 0, comment_at, len(comment), 0, 0, 1, 1),
        (name(".reginfo"), 0x70000006, 0, 0, reginfo_at, len(reginfo), 0, 0, 4, 1),
    ]
    return (head.ljust(IMAGE_OFFSET, b"\0") + image + names + comment + reginfo
            + b"".join(struct.pack("<10I", *s) for s in sections))


def build_object(source: Path) -> None:
    out = BUILD / "obj" / source.relative_to(ROOT)
    out = out.with_name(out.name + ".o")
    out.parent.mkdir(parents=True, exist_ok=True)
    if source.suffix == ".s":
        run(f"{BINUTILS}as", *ASFLAGS, "-o", out, source)
    elif source.suffix == ".c":
        run(TOOLS / "wibo", MWCC, "-c", *CFLAGS, "-o", out.relative_to(ROOT), source.relative_to(ROOT))
    else:
        run(f"{BINUTILS}objcopy", "-I", "binary", "-O", "elf32-littlemips", "-B", "mips:5900", source, out)


def c_functions(linked: bytes, c_files: list[Path]) -> dict[int, tuple[int, str]]:
    """Address -> (size, name) of every function that came from C, read from the objects and the linked file."""
    def functions(data: bytes):
        shoff, count = struct.unpack_from("<I", data, 32)[0], struct.unpack_from("<H", data, 48)[0]
        secs = [struct.unpack_from("<10I", data, shoff + 40 * i) for i in range(count)]
        table = next(s for s in secs if s[1] == 2)
        strings = secs[table[6]][4]
        for at in range(table[4], table[4] + table[5], 16):
            n, value, size, info, _, section = struct.unpack_from("<IIIBBH", data, at)
            text = data[strings + n:data.index(b"\0", strings + n)].decode("latin-1")
            yield text, value, size, info & 15, section

    addresses = {n: v for n, v, _, _, section in functions(linked) if section}
    found = {}
    for path in c_files:
        obj = BUILD / "obj" / path.relative_to(ROOT)
        for n, _, size, kind, section in functions(obj.with_name(obj.name + ".o").read_bytes()):
            if kind == 2 and section:
                found[addresses[n]] = (size, n)
    return found


def write_functions(matched: dict[int, tuple[int, str]], asm_files: list[Path]) -> None:
    rows = {a: (size, name, "matched") for a, (size, name) in matched.items()}
    for path in asm_files:
        text = path.read_text()
        for m in re.finditer(r"^nonmatching (\w+), (0x\w+)\n\nglabel \1\n\s+/\* \w+ (\w{8}) ", text, re.M):
            rows[int(m[3], 16)] = (int(m[2], 16), m[1], "original")
    with (ROOT / "config/functions.csv").open("w", newline="") as f:
        out = csv.writer(f, lineterminator="\n")
        out.writerow(["address", "size", "name", "code", "status"])
        for a, (size, name, status) in sorted(rows.items()):
            code = "library" if any(lo <= a < hi for lo, hi in LIBRARY) else "game"
            out.writerow([f"{a:08X}", size, name, code, status])


def main() -> int:
    original = (ROOT / "orig/SLUS_209.98").read_bytes()
    BUILD.mkdir(exist_ok=True)
    if "--no-split" not in sys.argv:
        (BUILD / "original.bin").write_bytes(original[IMAGE_OFFSET:IMAGE_OFFSET + IMAGE_SIZE])
        for old in (ROOT / "asm").rglob("*.s"):
            old.unlink()
        run(sys.executable, "-m", "splat", "split", "config/splat.yaml")

    script = (BUILD / "link.ld").read_text()
    objects = dict.fromkeys(re.findall(r"build/obj/(\S+)\.o\(", script))
    sources = [ROOT / o for o in objects]
    with ThreadPoolExecutor() as pool:
        list(pool.map(build_object, sources))

    linked = BUILD / "linked.elf"
    run(f"{BINUTILS}ld", "-EL", "--no-warn-mismatch", "-T", "build/link.ld", "-T", "build/undefined_funcs.txt",
        "-T", "build/undefined_syms.txt", "-o", linked)
    run(f"{BINUTILS}objcopy", "-O", "binary", linked, BUILD / "image.bin")
    built = make_elf((BUILD / "image.bin").read_bytes())
    (BUILD / "SLUS_209.98").write_bytes(built)

    status = verify.main()
    if status:
        at = next((i for i, (a, b) in enumerate(zip(built, original)) if a != b), min(len(built), len(original)))
        print(f"sizes {len(built)} and {len(original)}, first difference at 0x{at + VRAM - IMAGE_OFFSET:08X}")
        return status
    c_files = [s for s in sources if s.suffix == ".c"]
    if "--update-functions" in sys.argv:
        write_functions(c_functions(linked.read_bytes(), c_files), [s for s in sources if s.suffix == ".s"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
