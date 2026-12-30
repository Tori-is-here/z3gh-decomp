# z3gh-decomp

A matching decompilation of *Dragon Ball Z: Budokai 3* (PlayStation 2, USA, Greatest Hits release). The goal is C/C++ source
that compiles to an executable byte-identical to the original, checked against a SHA-1 list.

No game files are in this repository. You need your own copy of the game.

## Progress

<!-- progress -->
| Code | Functions matched | Bytes matched |
|---|---|---|
| game | 15 / 4,758 (0.31%) | 1,012 / 1,667,500 (0.06%) |
| library | 0 / 3,674 (0.00%) | 0 / 532,128 (0.00%) |
| all | 15 / 8,432 (0.17%) | 1,012 / 2,199,628 (0.04%) |
<!-- /progress -->

## Building

Needs Linux x86-64 and Python 3.12 or newer.

```sh
pip install -r requirements.txt
python3 tools/setup.py <your disc image>   # checks the release, copies the executable to orig/
python3 tools/get_tools.py                 # downloads the pinned compiler and assembler
python3 tools/build.py                     # ends with: build/SLUS_209.98: OK
```

The build replaces parts of the disassembly with C from `src/`, links everything, and compares the
whole executable with `config/checksums.sha1`. Code and data that are not C yet come from your own copy.

| Command | What it does |
|---|---|
| `python3 tools/build.py --update-functions` | Also rewrites `config/functions.csv` from a build that matched |
| `python3 tools/progress.py --write` | Updates the progress table above |
| `python3 tools/guard.py` | Refuses tracked files that could be game data |

Run `git config core.hooksPath .githooks` once to run the guard before every commit.

## What is known

| | Greatest Hits | Original 2004 release |
|---|---|---|
| Executable | `SLUS_209.98`, 3,309,744 bytes | `SLUS_209.98`, 3,605,552 bytes |
| SHA-1 | `bfe2e92f904ef6ad2c9f781cefbb874cbed9aa93` | not checked here |
| Game compiler | Metrowerks 3.0.1b95 (040309), `-O3,p` | Metrowerks 3.0b52 (030722), per the projects below |

- The compiler was found by compiling the same C with 16 Metrowerks builds: only 3.0.1b95 gave the
  original bytes for `func_001A6710` and its neighbours. The code at 0x0012CCB0-0x0014F930 has not
  been tested and may use other settings.
- The edges between game and library code are inferred from how functions save registers.
- Function boundaries come from splat. A few may still be two functions joined together.

## References

- [Tayyab-H/DBZ-Budokai-3-Decomp](https://github.com/Tayyab-H/DBZ-Budokai-3-Decomp) and
  [manumastro/Budokai3Decomp](https://github.com/manumastro/Budokai3Decomp): existing matching
  decompilations of the original USA release. They showed which
  compiler family to test. No code from them is used here.
- [decompals/wibo](https://github.com/decompals/wibo) and
  [decompme/compilers](https://github.com/decompme/compilers).
