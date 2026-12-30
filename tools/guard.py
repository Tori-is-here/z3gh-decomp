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
    def git(*args: str) -> bytes:
        return subprocess.run(["git", "-C", str(ROOT), *args], check=True, capture_output=True).stdout

    bad = 0
    names = [n for n in git("ls-files", "-z").decode().split("\0") if n]
    for name in names:
        reason = problem(name, git("show", f":{name}"))  # the staged content, not the working copy
        if reason:
            print(f"{name} {reason}", file=sys.stderr)
            bad += 1
    print(f"{len(names)} tracked files checked, {bad} refused")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
