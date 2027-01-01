/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceSifLoadElfPart: from https://github.com/nathanialf/ico-pc (sce/libkernl/eeloadfile.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int func_001134A0(void *name, int sec, int out, int rpcno);
int func_001135A8(void *name, int sec, int out) { return func_001134A0(name, sec, out, 1); }
