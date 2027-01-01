# newlib files

The game links newlib 1.10.0 as its C library. Where a whole newlib source file compiles to the bytes in the game,
the file is kept here as it is in newlib 1.10.0 (tag `newlib-1_10_0` of sourceware's newlib repository), at the
path it has there, together with the headers it includes (`include/newlib/` holds newlib's `libc/include`).
Each file keeps the notice it came with; `LICENSES/newlib-NOTICES.txt` collects them.

The game's copy is a snapshot from between the 1.9.0 and 1.10.0 releases. Three files therefore come from 1.9.0
(tag `newlib-1_9_0`): `vfprintf.c`, `vfscanf.c` and `ef_asin.c`. The first two also carry a few small changes, listed
in a comment at the top of each. All other files are unchanged.

`config/units.csv` lists every function taken from a file here, with the flags the file was compiled with:
`-ffunction-sections` gives each function a section of its own, so that one file can serve several units.
Some files only match with a macro from newlib's own build, such as `-DINTERNAL_NEWLIB -DDEFINE_FREE` for the
`free` half of `mallocr.c`, or the two `_FLT_` macros that newlib sets for processors without infinities and
denormals. `-Wa,-g` keeps the assembler from filling delay slots that the compiler left empty, and `-fno-builtin`
makes the compiler call `fabs` and `fabsf` where the game does.

`include/newlib/stddef.h`, `stdarg.h`, `limits.h` and `float.h` stand in for the compiler's own headers and were
written for this project.
