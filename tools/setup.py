#!/usr/bin/env python3
"""Copy the game's executable from your own copy into orig/ and identify the release.

    python3 tools/setup.py <disc image | SLUS_209.98 | zip holding SLUS_209.98>

Disc images must have 2048-byte sectors (.iso).
"""
import hashlib
import json
import struct
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NAME = "SLUS_209.98"
SECTOR = 2048


def from_iso(path: Path) -> bytes:
    with path.open("rb") as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        lba, length = struct.unpack_from("<I", pvd, 158)[0], struct.unpack_from("<I", pvd, 166)[0]
        f.seek(lba * SECTOR)
        root = f.read(length)
        i = 0
        while i < len(root):
            n = root[i]
            if n == 0:
                i = (i // SECTOR + 1) * SECTOR
                continue
            name = root[i + 33:i + 33 + root[i + 32]].split(b";")[0].decode("latin-1")
            if name == NAME:
                start, size = struct.unpack_from("<I", root, i + 2)[0], struct.unpack_from("<I", root, i + 10)[0]
                f.seek(start * SECTOR)
                data = f.read(size)
                if len(data) != size:
                    raise ValueError("the disc image ends too early")
                return data
            i += n
    raise ValueError(f"{NAME} is not on this disc")


def read_executable(path: Path) -> bytes:
    with path.open("rb") as f:
        head = f.read(4)
        f.seek(16 * SECTOR + 1)
        is_iso = f.read(5) == b"CD001"
    if is_iso:
        return from_iso(path)
    if head == b"PK\3\4":
        with zipfile.ZipFile(path) as z:
            if NAME not in z.namelist():
                raise ValueError(f"{NAME} is not in this zip")
            return z.read(NAME)
    if head == b"\x7fELF":
        return path.read_bytes()
    raise ValueError("not a 2048-byte-sector disc image, a zip or a PS2 executable")


def identify(data: bytes, releases: dict) -> str | None:
    digest = hashlib.sha256(data).hexdigest()
    return next((k for k, r in releases.items() if r["sha256"] == digest), None)


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    try:
        data = read_executable(Path(sys.argv[1]))
        if data[:4] != b"\x7fELF":
            raise ValueError(f"{NAME} is not an ELF executable")
    except (OSError, ValueError, zipfile.BadZipFile) as e:
        print(f"error: {e}", file=sys.stderr)
        return 1
    releases = json.loads((ROOT / "config/releases.json").read_text())
    release = identify(data, releases)
    print(f"size    {len(data)}\nsha1    {hashlib.sha1(data).hexdigest()}\nsha256  {hashlib.sha256(data).hexdigest()}")
    print(f"release {release or 'unknown: not in config/releases.json, so nothing was copied'}")
    if not release:
        return 1
    if not releases[release]["supported"]:
        print("This project targets the Greatest Hits release, so nothing was copied.", file=sys.stderr)
        return 1
    (ROOT / "orig").mkdir(exist_ok=True)
    (ROOT / "orig" / NAME).write_bytes(data)
    print(f"copied to orig/{NAME}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
