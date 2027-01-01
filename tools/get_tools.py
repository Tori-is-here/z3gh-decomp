#!/usr/bin/env python3
"""Download the pinned compiler tools into toolchain/ and check their SHA-256 (Linux x86-64)."""
import hashlib
import io
import json
import sys
import tarfile
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main() -> int:
    for tool, spec in json.loads((ROOT / "config/toolchain.json").read_text()).items():
        single = not spec["url"].endswith((".tar.gz", ".tar.xz"))
        dest = ROOT / "toolchain" if single else ROOT / "toolchain" / tool

        def wrong() -> list[str]:
            return [n for n, digest in spec["files"].items()
                    if not (dest / n).is_file() or hashlib.sha256((dest / n).read_bytes()).hexdigest() != digest]

        if wrong():
            dest.mkdir(parents=True, exist_ok=True)
            with urllib.request.urlopen(spec["url"]) as r:
                data = r.read()
            if single:
                (dest / next(iter(spec["files"]))).write_bytes(data)
            else:
                with tarfile.open(fileobj=io.BytesIO(data)) as t:
                    t.extractall(dest, filter="data")
        if wrong():
            print(f"{tool}: SHA-256 mismatch in {', '.join(wrong())}", file=sys.stderr)
            return 1
        for n in spec["files"]:
            (dest / n).chmod(0o755)
        print(f"{tool}: ok")
    return 0


if __name__ == "__main__":
    sys.exit(main())
