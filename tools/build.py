#!/usr/bin/env python3
"""Build build/SLUS_209.98 from src/ and the split of your own executable, then check its SHA-1.

    python3 tools/build.py [--no-split] [--update-functions]

splat disassembles orig/SLUS_209.98 into asm/ and build/ (both ignored by git). C replaces it in two ways:

- a whole source file, listed as `c` in config/splat.yaml;
- a single function, listed in config/units.csv with its address, compiler and flags. The `data` column
  says where each data section of the compiled object (section number:address) sits in the program. That
  data is linked from the original, and the build checks that the compiled copy is identical.

--no-split reuses the last split. --update-functions rewrites config/functions.csv, only after the SHA-1
check has passed.
"""
import csv
import functools
import hashlib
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
COMPILER = "3.0.1b95"  # for whole files; units name their own
COMPILERS = {"3.0.1b95": "mwcps2-3.0.1b95-040309", "3.0b52": "mwcps2-3.0b52-030722"}
# Sony's compiler, for the libraries: the folder inside toolchain/ee-gcc-<version> that holds cc1.
EE_GCC = {"2.9-991111-01": "2.9-ee-991111-01", "2.96": "2.96-ee-001003-1"}
CFLAGS = ["-O3,p"]
INCLUDES = ["-nostdinc", "-I-", "-i", "include", "-cwd", "include"]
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


def object_path(source: Path) -> Path:
    out = BUILD / "obj" / source.relative_to(ROOT)
    return out.with_name(out.name + ".o")


def cached(out: Path, inputs: list[str], *command) -> None:
    """Run the command that writes `out`, unless the last run had the same inputs."""
    out.parent.mkdir(parents=True, exist_ok=True)
    key = hashlib.sha256("\0".join([*inputs, *map(str, command)]).encode()).hexdigest()
    stamp = out.with_name(out.name + ".key")
    if out.exists() and stamp.exists() and stamp.read_text() == key:
        return
    stamp.unlink(missing_ok=True)
    run(*command)
    stamp.write_text(key)


def compile_c(source: Path, out: Path, compiler: str, flags: list[str], headers: str) -> None:
    compiler, _, assembler = compiler.partition("+as-")  # "2.9-991111-01+as-2.96": the other version's assembler
    if compiler in EE_GCC:
        tools = TOOLS / f"ee-gcc-{compiler}"
        assembly = out.with_suffix(".s")
        cached(assembly, [source.read_text(), headers], tools / "bin/ee-gcc",
               f"-B{tools}/lib/gcc-lib/ee/{EE_GCC[compiler]}/", *flags, "-nostdinc", "-Iinclude", "-S",
               "-o", assembly.relative_to(ROOT), source.relative_to(ROOT))
        cached(out, [assembly.read_text()], TOOLS / f"ee-gcc-{assembler or compiler}" / "ee/bin/as", "-EL", "-G0",
               *(["-g"] if "-Wa,-g" in flags else []),  # which leaves empty delay slots empty
               "-o", out.relative_to(ROOT), assembly.relative_to(ROOT))
        return
    cached(out, [source.read_text(), headers], TOOLS / "wibo", TOOLS / COMPILERS[compiler] / "mwccps2.exe",
           "-c", *flags, *INCLUDES, "-o", out.relative_to(ROOT), source.relative_to(ROOT))


def alignment(address: int) -> int:
    """Metrowerks functions start at multiples of 16, library functions at multiples of 8."""
    return 16 if address % 16 == 0 else 8


def assemble(source: Path, out: Path) -> None:
    macros = "".join(p.read_text() for p in sorted((BUILD / "include").glob("*.inc")))
    cached(out, [source.read_text(), macros], f"{BINUTILS}as", *ASFLAGS, "-o", out, source)
    obj = Object(out.read_bytes())
    for header, s in zip(obj.headers, obj.sections):
        if match := re.fullmatch(r"\.text(?:\.([0-9A-F]{8}))?", obj.text(obj.names + s[0])):
            struct.pack_into("<I", obj.data, header + 32, alignment(int(match[1] or "0", 16)))
    out.write_bytes(obj.data)


def build_object(source: Path, headers: str) -> None:
    out = object_path(source)
    if source.suffix == ".c":
        compile_c(source, out, COMPILER, CFLAGS, headers)
        return
    out.parent.mkdir(parents=True, exist_ok=True)
    run(f"{BINUTILS}objcopy", "-I", "binary", "-O", "elf32-littlemips", "-B", "mips:5900",
        "--set-section-alignment", ".data=16", source, out)


class Object:
    """The parts of an ELF file that the build reads or changes."""

    def __init__(self, data: bytes):
        self.data = bytearray(data)
        shoff, count = struct.unpack_from("<I", data, 32)[0], struct.unpack_from("<H", data, 48)[0]
        self.headers = [shoff + 40 * i for i in range(count)]
        self.sections = [struct.unpack_from("<10I", data, at) for at in self.headers]
        self.names = self.sections[struct.unpack_from("<H", data, 50)[0]][4]
        self.table = next(s for s in self.sections if s[1] == 2)
        self.strings = self.sections[self.table[6]][4]

    def text(self, at: int) -> str:
        return self.data[at:self.data.index(b"\0", at)].decode("latin-1")

    def symbols(self):
        """(position of the entry, name, value, size, type, section)"""
        for at in range(self.table[4], self.table[4] + self.table[5], 16):
            n, value, size, info, _, section = struct.unpack_from("<IIIBBH", self.data, at)
            yield at, self.text(self.strings + n), value, size, info & 15, section


@functools.lru_cache(maxsize=None)
def named_addresses() -> dict[str, int]:
    """The names in config/symbols.txt and config/aliases.txt."""
    lines = "\n".join((ROOT / f"config/{n}.txt").read_text() for n in ("symbols", "aliases"))
    return {n: int(a, 16) for n, a in re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", lines, re.M)}


def known_address(name: str) -> int | None:
    match = re.fullmatch(r"(?:func|D)_([0-9A-F]{8})", name)
    return named_addresses().get(name, int(match[1], 16) if match else None)


def prepare_unit(unit: dict, image: bytes) -> tuple[int, set[str]]:
    """Make the object link as one function at its address. Returns its size and the names it needs."""
    source, name = unit["source"], unit["name"]
    obj = Object(unit["object"].read_bytes())
    found = [(value, size, section) for _, n, value, size, kind, section in obj.symbols()
             if n == name and kind == 2 and section]
    if len(found) != 1 or found[0][0]:
        sys.exit(f"{source}: {name} is not at the start of a section of its own")
    _, size, own = found[0]
    size = size or obj.sections[own][5]

    placed = {int(k): int(v, 16) for k, v in (p.split(":") for p in unit["data"].split())}
    for index, address in placed.items():
        _, kind, flags, _, offset, length, *_ = obj.sections[index]
        if kind != 1 or flags & 4:  # no bytes, or another function of this file, which has a unit of its own
            continue
        skip = {}
        for s in obj.sections:
            if s[1] == 9 and s[7] == index:
                for r in range(s[4], s[4] + s[5], 8):
                    at, info = struct.unpack_from("<II", obj.data, r)
                    target = struct.unpack_from("<IIIBBH", obj.data, obj.table[4] + 16 * (info >> 8))
                    if target[5] == own:
                        base = int(unit["address"], 16) + target[1]
                    elif target[5] in placed:  # a table of strings that are in this file as well
                        base = placed[target[5]] + target[1]
                    else:  # a pointer to something that this file only declares
                        base = None if target[5] else known_address(obj.text(obj.strings + target[0]))
                    if info & 255 != 2 or base is None:
                        sys.exit(f"{source}: unsupported relocation in placed data")
                    skip[at] = base
        data = bytearray(obj.data[offset:offset + length])
        for at, base in skip.items():
            struct.pack_into("<I", data, at, base + struct.unpack_from("<I", data, at)[0])
        if data != image[address - VRAM:address - VRAM + length]:
            sys.exit(f"{source}: the data of {name} differs from the original at 0x{address:08X}")

    used = set()
    for s in obj.sections:
        if s[1] == 9 and s[7] == own:
            used |= {struct.unpack_from("<I", obj.data, r + 4)[0] >> 8 for r in range(s[4], s[4] + s[5], 8)}
    needs = set()
    for at, n, value, _, kind, section in list(obj.symbols()):
        index = (at - obj.table[4]) // 16
        if section == own and kind == 2 and n == name and not obj.data[at + 12] >> 4:
            needs.add(n)  # static here, but other files call it as well
        if section in placed:
            struct.pack_into("<I", obj.data, at + 4, placed[section] + value)
            struct.pack_into("<H", obj.data, at + 14, 0xFFF1)  # an absolute address
            if kind == 3:  # the linker would ignore the value of a section symbol
                obj.data[at + 12] &= 0xF0
            elif obj.sections[section][2] & 4:  # another function of this file: its own unit defines the name
                obj.data[at + 12] &= 15
        elif index in used and section == 0:
            needs.add(n)
        elif index in used and section != own and kind == 2 and obj.data[at + 12] >> 4 and known_address(n):
            # an inline function that also stands alone in the original: call that one
            struct.pack_into("<II", obj.data, at + 4, 0, 0)
            struct.pack_into("<BBH", obj.data, at + 12, 1 << 4 | kind, 0, 0)
            needs.add(n)
        elif index in used and section != own and kind == 2 and known_address(n):
            # A static function: the caller relies on the registers it leaves alone, so both share a source file.
            # A local symbol cannot be undefined, so this one gets the address of the original.
            struct.pack_into("<I", obj.data, at + 4, known_address(n))
            struct.pack_into("<H", obj.data, at + 14, 0xFFF1)
        elif index in used and section != own and kind == 3 and (base := next(
                (known_address(f) for _, f, v, _, k, s in obj.symbols() if s == section and k == 2 and v == 0), None)):
            # GCC's assembler refers to another function of the file by its section: use the original's address.
            struct.pack_into("<I", obj.data, at + 4, base)
            struct.pack_into("<H", obj.data, at + 14, 0xFFF1)
            obj.data[at + 12] &= 0xF0  # the linker would ignore the value of a section symbol
        elif index in used and section != own:
            sys.exit(f"{source}: {name} uses {n}, which has no address in config/units.csv")
        elif section not in (0, own) and section < 0xFF00 and kind != 3:
            obj.data[at + 12] &= 15  # another function or its data: keep the name out of the link
    # A section name of its own, in a copy of the name table at the end of the file.
    table = struct.unpack_from("<H", obj.data, 50)[0]
    start, length = obj.sections[table][4:6]
    names = obj.data[start:start + length] + f".text.{unit['address']}".encode() + b"\0"
    comment = len(names)
    names += b".comment\0"
    for index, (header, s) in enumerate(zip(obj.headers, obj.sections)):
        if index != own and s[2] & 2:
            struct.pack_into("<I", obj.data, header, comment)  # discarded by the linker script
    # Merging would rebase a gp-relative reference to a local symbol, so such a unit is linked by itself.
    infos = [struct.unpack_from("<I", obj.data, r + 4)[0] for s in obj.sections
             if s[1] == 9 and s[7] == own for r in range(s[4], s[4] + s[5], 8)]
    alone = any(i & 255 == 7 and not obj.data[obj.table[4] + 16 * (i >> 8) + 12] >> 4 for i in infos)
    unit["file"] = unit["linked"] if alone else BUILD / "obj/units.o"

    struct.pack_into("<I", obj.data, obj.headers[own], length)
    struct.pack_into("<I", obj.data, obj.headers[own] + 32, alignment(int(unit["address"], 16)))
    struct.pack_into("<II", obj.data, obj.headers[table] + 16, len(obj.data), len(names))
    unit["linked"].write_bytes(obj.data + names)
    return size, needs


def merge_units(units: list[dict]) -> None:
    """One object with every unit: the linker searches its whole list of files for each line of the script."""
    listing = BUILD / "units.txt"
    listing.write_text("\n".join(str(u["linked"].relative_to(ROOT)) for u in units
                                 if u["file"] != u["linked"]) + "\n")
    run(f"{BINUTILS}ld", "-EL", "-r", "--no-warn-mismatch", "-o", BUILD / "obj/units.o", f"@{listing}")


def replace_functions(units: list[dict], script: str) -> str:
    """Cut the units' functions out of the disassembly and put their objects there in the linker script."""
    left = {int(u["address"], 16): u for u in units}
    for path in sorted((ROOT / "asm").glob("*.s")):
        head, *blocks = re.split(r"(?=^nonmatching )", path.read_text(), flags=re.M)
        starts = [int(re.search(r"/\* \w+ (\w{8}) ", b)[1], 16) for b in blocks]
        line = f"build/obj/asm/{path.name}.o(.text);"
        order, out, cut = [line], [head], False
        for i, (start, block) in enumerate(zip(starts, blocks)):
            unit = left.pop(start, None)
            if unit:
                following = starts[i + 1] if i + 1 < len(starts) else None
                align = 8 if unit["compiler"].partition("+as-")[0] in EE_GCC else 16
                end = start + unit["size"]
                new_file = following == end + 63 & -64  # the next source file starts at a multiple of 64
                if following and not new_file and following != end + align - 1 & -align:
                    sys.exit(f"{unit['source']}: {unit['name']} is {unit['size']} bytes, but the next function "
                             f"is at 0x{following:08X}")
                order.append(f"{unit['file'].relative_to(ROOT)}(.text.{start:08X});")
                if new_file:
                    order.append(". = ALIGN(64);")
                cut = True
                continue
            if cut:
                out.append(f'.section .text.{start:08X}, "ax"\n\n')
                order.append(f"build/obj/asm/{path.name}.o(.text.{start:08X});")
                cut = False
            out.append(block)
        (BUILD / "asm").mkdir(exist_ok=True)
        (BUILD / "asm" / path.name).write_text("".join(out))
        if line not in script:
            sys.exit(f"{line} is not in the linker script")
        script = script.replace(line, "\n        ".join(order))
    if left:
        sys.exit("no function starts at " + ", ".join(f"0x{a:08X}" for a in left))
    return script


def c_functions(linked: bytes, c_files: list[Path], units: list[dict]) -> dict[int, tuple[int, str]]:
    """Address -> (size, name) of every function that came from C, read from the objects and the linked file."""
    addresses = {n: value for _, n, value, _, _, section in Object(linked).symbols() if section}
    found = {addresses[n]: (size, n) for path in c_files
             for _, n, _, size, kind, section in Object(object_path(path).read_bytes()).symbols()
             if kind == 2 and section}
    return found | {int(u["address"], 16): (u["size"], u["name"]) for u in units}


def write_functions(matched: dict[int, tuple[int, str]], asm_files: list[Path]) -> None:
    rows = {}
    for path in asm_files:
        text = path.read_text()
        for m in re.finditer(r"^nonmatching (\w+), (0x\w+)\n\nglabel \1\n\s+/\* \w+ (\w{8}) ", text, re.M):
            rows[int(m[3], 16)] = (int(m[2], 16), m[1], "original")
    rows |= {a: (size, name, "matched") for a, (size, name) in matched.items()}
    with (ROOT / "config/functions.csv").open("w", newline="") as f:
        out = csv.writer(f, lineterminator="\n")
        out.writerow(["address", "size", "name", "code", "status"])
        for a, (size, name, status) in sorted(rows.items()):
            code = "library" if any(lo <= a < hi for lo, hi in LIBRARY) else "game"
            out.writerow([f"{a:08X}", size, name, code, status])


def main() -> int:
    original = (ROOT / "orig/SLUS_209.98").read_bytes()
    image = original[IMAGE_OFFSET:IMAGE_OFFSET + IMAGE_SIZE]
    BUILD.mkdir(exist_ok=True)
    if "--no-split" not in sys.argv:
        (BUILD / "original.bin").write_bytes(image)
        for old in (ROOT / "asm").rglob("*.s"):
            old.unlink()
        run(sys.executable, "-m", "splat", "split", "config/splat.yaml")

    headers = "\0".join(p.name + p.read_text() for d in ("include", "src") for p in sorted((ROOT / d).rglob("*.h")))
    with (ROOT / "config/units.csv").open(newline="") as f:
        units = list(csv.DictReader(f))
    if len({u["address"] for u in units}) != len(units):
        sys.exit("config/units.csv lists an address twice")
    jobs = {}
    for u in units:
        folder = BUILD / "obj/units" / u["compiler"] / u["flags"].replace(" ", "_").replace(",", "")
        u["object"] = folder / (u["source"] + ".o")
        u["linked"] = BUILD / "obj/linked" / f"{u['address']}.o"
        jobs[u["object"]] = (ROOT / u["source"], u["object"], u["compiler"], u["flags"].split(), headers)
    (BUILD / "obj/linked").mkdir(parents=True, exist_ok=True)

    # Splat's script gives every input section the same alignment; here each section brings its own.
    script = (BUILD / "link.ld").read_text().replace(" SUBALIGN(16)", "")
    sources = [ROOT / o for o in dict.fromkeys(re.findall(r"build/obj/(\S+)\.o\(", script))]
    with ThreadPoolExecutor() as pool:
        list(pool.map(lambda job: compile_c(*job), jobs.values()))
        needs = set()
        for u in units:
            u["size"], names = prepare_unit(u, image)
            needs |= names
        merge_units(units)
        (BUILD / "units.ld").write_text(replace_functions(units, script))
        assembly = {s: BUILD / "asm" / s.name for s in sources if s.suffix == ".s"}
        rest = [s for s in sources if s not in assembly]
        list(pool.map(lambda s: build_object(s, headers), rest))
        list(pool.map(lambda s: assemble(assembly[s], object_path(s)), assembly))

    # Unnamed functions and data carry their address in their name.
    symbols = [f"{n} = 0x{m[1]};" for n in sorted(needs) if (m := re.fullmatch(r"(?:func|D)_([0-9A-F]{8})", n))]
    symbols += [line.split("//")[0] for line in (ROOT / "config/symbols.txt").read_text().splitlines()]
    (BUILD / "unit_symbols.ld").write_text("\n".join(symbols) + "\n")
    linked = BUILD / "linked.elf"
    run(f"{BINUTILS}ld", "-EL", "--no-warn-mismatch", "-T", "build/units.ld", "-T", "build/undefined_funcs.txt",
        "-T", "build/undefined_syms.txt", "-T", "build/unit_symbols.ld",
        "-T", "config/aliases.txt", "-o", linked)
    run(f"{BINUTILS}objcopy", "-O", "binary", "-j", ".main", linked, BUILD / "image.bin")
    built = make_elf((BUILD / "image.bin").read_bytes())
    (BUILD / "SLUS_209.98").write_bytes(built)

    status = verify.main()
    if status:
        at = next((i for i, (a, b) in enumerate(zip(built, original)) if a != b), min(len(built), len(original)))
        print(f"sizes {len(built)} and {len(original)}, first difference at 0x{at + VRAM - IMAGE_OFFSET:08X}")
        return status
    if "--update-functions" in sys.argv:
        c_files = [s for s in rest if s.suffix == ".c"]
        write_functions(c_functions(linked.read_bytes(), c_files, units), list(assembly))
    return 0


if __name__ == "__main__":
    sys.exit(main())
