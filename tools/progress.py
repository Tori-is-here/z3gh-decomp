#!/usr/bin/env python3
"""Report progress from config/functions.csv (address,size,name,code,status).

`code` is `game` or `library`. `status` is `matched` only for a function whose C compiles to the
original bytes; anything else counts as not done. Use --write to update the table in README.md.
"""
import csv
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
START, END = "<!-- progress -->", "<!-- /progress -->"


def table(rows: list[dict]) -> str:
    if not rows:
        return "No functions are listed yet: the executable has not been split."
    out = ["| Code | Functions matched | Bytes matched |", "|---|---|---|"]
    for label, part in [(k, [r for r in rows if r["code"] == k]) for k in ("game", "library")] + [("all", rows)]:
        done = [r for r in part if r["status"] == "matched"]
        size, total = sum(int(r["size"]) for r in done), sum(int(r["size"]) for r in part)
        # Rounded down, so that 100% always means finished.
        pct = lambda a, b: f"{a:,} / {b:,} ({a * 10000 // b / 100 if b else 0:.2f}%)"
        out.append(f"| {label} | {pct(len(done), len(part))} | {pct(size, total)} |")
    return "\n".join(out)


def main() -> int:
    path = ROOT / "config/functions.csv"
    with path.open(newline="") as f:
        text = table(list(csv.DictReader(f)))
    print(text)
    if "--write" in sys.argv:
        readme = ROOT / "README.md"
        head, rest = readme.read_text().split(START)
        readme.write_text(f"{head}{START}\n{text}\n{END}{rest.split(END)[1]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
