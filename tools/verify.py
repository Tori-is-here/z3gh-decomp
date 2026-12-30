#!/usr/bin/env python3
"""Check built files against a SHA-1 list in `sha1sum` format, with paths relative to the repository.

    python3 tools/verify.py [config/checksums.sha1]
"""
import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def check(listing: str, root: Path) -> list[tuple[str, str]]:
    results = []
    for line in listing.splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        digest, name = line.split(maxsplit=1)
        path = root / name.lstrip("*")
        if not path.is_file():
            results.append((name, "MISSING"))
        else:
            same = hashlib.sha1(path.read_bytes()).hexdigest() == digest.lower()
            results.append((name, "OK" if same else "DIFFERENT"))
    return results


def main() -> int:
    path = Path(sys.argv[1]) if __name__ == "__main__" and len(sys.argv) > 1 else ROOT / "config/checksums.sha1"
    results = check(path.read_text(), ROOT)
    for name, state in results:
        print(f"{name}: {state}")
    if not results:
        print("The SHA-1 list is empty, so nothing was verified.", file=sys.stderr)
    return 0 if results and all(s == "OK" for _, s in results) else 1


if __name__ == "__main__":
    sys.exit(main())
