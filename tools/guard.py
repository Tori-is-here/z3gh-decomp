#!/usr/bin/env python3
"""Fail if a file tracked by git could be game data.

The repository holds text only. A tracked file must be UTF-8 text, under the size limit, and
outside the folders that hold disc contents. Run by CI, and by git before each commit after
`git config core.hooksPath .githooks`.
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOCAL_ONLY = {"orig", "iso", "disc", "assets", "asm", "build", "toolchain"}
MAX_BYTES = 2_000_000


def problem(name: str, data: bytes) -> str | None:
    if name.split("/")[0] in LOCAL_ONLY:
        return "is in a folder for local game files"
    if len(data) > MAX_BYTES:
        return f"is larger than {MAX_BYTES:,} bytes"
    if b"\0" in data:
        return "is binary"
    try:
        data.decode("utf-8")
    except UnicodeDecodeError:
        return "is not UTF-8 text"
    return None


def main() -> int:
    def git(*args: str, stdin: bytes = b"") -> bytes:
        return subprocess.run(["git", "-C", str(ROOT), *args], check=True, capture_output=True, input=stdin).stdout

    bad = 0
    # The staged content, not the working copy: each line is "mode object stage<tab>name".
    entries = [e.split("\t", 1) for e in git("ls-files", "-s", "-z").decode().split("\0") if e]
    names = [name for _, name in entries]
    objects = [info.split()[1] for info, _ in entries]
    blobs, at = git("cat-file", "--batch", stdin="\n".join(objects).encode() + b"\n"), 0
    for name, expected in zip(names, objects):
        end = blobs.index(b"\n", at)
        found, kind, size = blobs[at:end].decode().split()
        if (found, kind) != (expected, "blob"):
            sys.exit(f"{name}: git returned {kind} {found}")
        data = blobs[end + 1:end + 1 + int(size)]
        at = end + 1 + int(size) + 1
        reason = problem(name, data)
        if reason:
            print(f"{name} {reason}", file=sys.stderr)
            bad += 1
    print(f"{len(names)} tracked files checked, {bad} refused")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
