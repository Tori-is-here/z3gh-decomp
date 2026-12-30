# z3gh-decomp

A matching decompilation of *Dragon Ball Z: Budokai 3* (PlayStation 2). The goal is C/C++ source
that compiles to an executable byte-identical to the original, checked against a SHA-1 list.

No game files are in this repository. You need your own copy of the game.

## Progress

<!-- progress -->
No functions are listed yet: the executable has not been split.
<!-- /progress -->

## Tools

| Command | What it does |
|---|---|
| `python3 tools/setup.py <disc image>` | Copies the executable from your disc image into `orig/` and identifies the release |
| `python3 tools/get_tools.py` | Downloads the pinned Metrowerks compiler and wibo, which runs it on Linux |
| `python3 tools/verify.py` | Checks the build against `config/checksums.sha1` |
| `python3 tools/progress.py --write` | Updates the progress table above |
| `python3 tools/guard.py` | Refuses tracked files that could be game data |

Run `git config core.hooksPath .githooks` once to run the guard before every commit.

## References

- [Tayyab-H/DBZ-Budokai-3-Decomp](https://github.com/Tayyab-H/DBZ-Budokai-3-Decomp) and
  [manumastro/Budokai3Decomp](https://github.com/manumastro/Budokai3Decomp): existing matching
  decompilations of the original USA release. The compiler version and the expected executable
  hash come from them.
- [decompals/wibo](https://github.com/decompals/wibo) and
  [decompme/compilers](https://github.com/decompme/compilers).
