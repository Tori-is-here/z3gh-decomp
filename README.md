# z3gh-decomp

A matching decompilation of *Dragon Ball Z: Budokai 3* (PlayStation 2, USA, Greatest Hits release). The goal is C/C++ source
that compiles to an executable byte-identical to the original, checked against a SHA-1 list.

No game files are in this repository. You need your own copy of the game.

## Progress

<!-- progress -->
| Code | Functions matched | Bytes matched |
|---|---|---|
| game | 4,696 / 4,767 (98.51%) | 1,627,796 / 1,667,440 (97.62%) |
| library | 3,431 / 3,675 (93.36%) | 489,464 / 532,128 (91.98%) |
| all | 8,127 / 8,442 (96.26%) | 2,117,260 / 2,199,568 (96.25%) |
<!-- /progress -->

## Building

Needs Linux x86-64, Python 3.12 or newer, and the 32-bit C library for Sony's compilers (on Debian and Ubuntu:
`dpkg --add-architecture i386`, `apt update`, `apt install libc6:i386`).

```sh
pip install -r requirements.txt
python3 tools/setup.py <your disc image>   # checks the release, copies the executable to orig/
python3 tools/get_tools.py                 # downloads the pinned compilers and assemblers
python3 tools/build.py                     # ends with: build/SLUS_209.98: OK
```

The build replaces parts of the disassembly with C from `src/`, links everything, and compares the
whole executable with `config/checksums.sha1`. Code and data that are not C yet come from your own copy.

C comes in two forms: whole source files, listed in `config/splat.yaml`, and single functions, listed
in `config/units.csv` with the compiler and flags each one needs. Data that a compiled function brings
along, such as strings and tables, is also compared with the original.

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
| Compiler for 0x001A6690 onwards | Metrowerks 3.0.1b95 (040309) | Metrowerks 3.0b52 (030722) |
| Compiler for 0x0031C980-0x0031E1F0 and 0x0031F270-0x003218D0 | Metrowerks 3.0b52 (030722), `-O1,p` | not checked here |
| Compiler for 0x0012CCB0-0x0014F9B0 | Metrowerks 3.0b52 (030722), except `initialize_runtime` (0x0014EEF0): 3.0.1b95 at `-O2,p` | Metrowerks 3.0b52 (030722) |
| Compiler for Sony's SDK libraries | ee-gcc 2.9-991111-01, `-O2 -G0` | the same |
| Compiler for newlib and the CRI middleware | ee-gcc 2.96 (001003-1), `-O2 -G0` | the same |
| Assembler for some library objects | newlib's double and stdio functions were assembled with `as -g` (`-Wa,-g` in `config/units.csv`), which leaves empty delay slots alone; two SDK functions compiled by 2.9 were assembled by the `as` of 2.96 (`2.9-991111-01+as-2.96`) | not checked here |

- The library functions in `src/library` are the same in both releases, apart from their addresses, wherever they
  have been compared. They are compiled and assembled with Sony's own tools and start at multiples of 8.
- The Greatest Hits compilers were found by compiling C with 16 Metrowerks builds and comparing the
  code. The 2004 column comes from the projects below.
- Much of what matched the 2004 compiler needs different C here. What helped most often: `if`/`else` where
  the older code returned early, or the reverse; pointer types for variables that hold pointers, because
  the compiler orders and branches differently for integers; no `const` on a pointer that the function
  reads through; and the small inlined helper in `include/task_callback.h` for giving a task its next
  callback. Also: loops that index by the counter instead of stepping a pointer, `break` instead of `return`
  inside a final loop or `switch`, `switch` with a single case, `x += y` for a value computed in two steps, and
  float parameters after the pointers. Reading through a pointer to a structure, rather than
  `*(s32 *)((s8 *)p + 0x10)`, also changes which offsets the compiler keeps in the load. When a value is
  tested against zero, a pointer and an integer give a different branch layout. Functions that take `s16` or
  `s8` arguments need that in their prototype.
- Most game functions come out the same at `-O3,p` and `-O4,p`. A small number match only at one of the two, and
  they lie among each other over the whole range, so `config/units.csv` gives the level for each file. Try
  `-O4,p` when the original keeps an address or a loop constant in a register and `-O3,p` works it out again.
- The length of a frame is one global here, `D_0042803C`. The 2004 release works it out each time, as 1.2 or
  1.0 depending on the video mode. Battle code reads the frame length and a "held" flag through small inlined
  functions, `frame_step` and `battle_held`.
- Many menu functions copy a list of commands from a local array with initial values, such as
  `s16 list[8] = {...}`. Calls through a constant table of callbacks often pass no arguments.
- Extra parentheses can change which registers the compiler picks, as in `src/unsorted/func_002BF3A0.c`. Don't
  tidy a matched file without building it again.
- The order of a function's local declarations also decides which registers it uses. When only registers
  differ, try that first. It cannot change what the code does. The order in which locals get their first
  value matters in the same way, so declare them first and assign them afterwards.
- When an early test branches to a point just before the end of the function, the first tests are plain
  `return`s and the rest was an inlined function whose returns meet in one place.
- Four floats copied from a constant to a local vector must be copied one element at a time, but four `s16`
  must be copied as a structure. `scene->nodes[i]` and `*(base + i * size)` add in a different order.
- The game mode callbacks all start with the inlined test in `include/mode_exit.h`. Greatest Hits added a
  button that leaves the mode there.
- Structures that grew, by offset in the 2004 release: the battle context at `D_00428160` is 0x40 larger from
  about 0x88A0 on; a fighter is 0x2030 bytes instead of 0x2020, with fields 0x17D0-0x18AC four bytes later;
  each of the eight records of 0x190 bytes in the scene context at `D_00427A04` is now 0x1E0;
  a video playback slot is 0x110 bytes instead of 0x108.
- The disc file service, the memory card service and the controller code lie among the game code but were
  built with the older compiler at `-O1,p`. Assertion strings still hold two of the source names,
  `amCdFs.c` and `amMc.c`. They are in `src/file_service`, `src/memory_card` and `src/controller`.
- `p ? (void *)1 : 0` compiles to `movz`; the same with integers does not. The older compiler also cares
  whether a loop counter is declared inside a block or at the top of the function.
- When two variables are equally good candidates for a register, the compiler's choice can depend on the path of
  the folder it runs in, so a function can match in one copy of this repository and not in another. After
  writing a function, build it in a few folders with different names. `src/unsorted/func_002FF220.c` needed
  another form (`get_timeline`) for that reason.
- A `static` function defined earlier in the same file tells the compiler which registers it leaves alone, and
  the caller then keeps values in them. Both functions then share a source file and have a line each in
  `config/units.csv`, as in `src/unsorted/func_0021C140.c`. The key search in `include/render_track_keys.h` is
  a header because four callers need it.
- Colours and positions given a value where they are declared are the union in `include/vector4.h`. The compiler
  copies such a constant twice, once whole and once element by element.
- A conversion counts as a copy, even between `s32` and `u32` or from a structure pointer to `void *`, and it
  changes which registers are picked. When only registers differ, try a `void *` parameter in an inlined
  function, or an unsigned term in a comparison, as in `src/unsorted/func_00308740.c`.
- A test for zero is laid out by type. For a pointer the guarded code stays in line, for an integer it often
  moves out of line, so a wrong layout can mean that the value is really a pointer, as in
  `src/unsorted/update_character_resource_component_bindings.c`. For a float, `if (x)` and `if (x != 0.0f)`
  also differ in both layout and operand order.
- The edges between game and library code are inferred from how functions save registers.
- Function boundaries come from splat. A few may still be two functions joined together.

### Names

- `func_XXXXXXXX` and `D_XXXXXXXX` are functions and data without a name yet, by address.
- Names in `src/library` that look like `sceSifSendCmd`, `ADXT_Pause` or `_malloc_r` come from the projects credited
  in each file, which took them from public SDKs, newlib and other games' symbols.
- Other names are listed in `config/symbols.txt`. They describe what the code does and are not the
  developers' own names. A few very small functions share identical code, so a name may belong to a
  neighbour with the same code.
- `..._old_XXXXXXXX`, and comments marked "(2004 release)", give an address in the 2004 release that has
  not been found in this one. Struct names such as `Obj_0026E000_a0` also carry 2004 addresses.

## Credits

Most of the C in `src/`, and the headers in `include/`, come from
[Tayyab-H/DBZ-Budokai-3-Decomp](https://github.com/Tayyab-H/DBZ-Budokai-3-Decomp) (commit `5001393`), a
decompilation of the 2004 release. This project imported the functions that also match Greatest Hits,
and changed their names and addresses to fit it. Others were rewritten here from that code until they
matched: their constants, structures or control flow differ from the 2004 version. Functions that had no C there, or none that came
close, were written here from the assembly: `src/main.c`, `src/game/unk_1A6690.c`, `src/file_service`,
`src/memory_card`, `src/controller` and part of `src/unsorted`.

The library code in `src/library` was adapted from
[manumastro/Budokai3Decomp](https://github.com/manumastro/Budokai3Decomp) (commit `9fc7233`), which wrote part of it and
took the rest from other decompilations. Each such file names its origin; files in `src/library` without a credit were
written here from the assembly, with first drafts by [m2c](https://github.com/matt-kempster/m2c). Only code under permissive licences (MIT, CC0,
newlib's BSD-style notices) was used: functions from sources under the AGPL or GPL, or without a licence, were left out.
Those projects' notices and the licences they list are in [LICENSES](LICENSES).

## References

- [manumastro/Budokai3Decomp](https://github.com/manumastro/Budokai3Decomp): another matching
  decompilation of the 2004 release. Some files above were adapted from it by Tayyab-H and say so at the top.
- [decompals/wibo](https://github.com/decompals/wibo) and
  [decompme/compilers](https://github.com/decompme/compilers).
