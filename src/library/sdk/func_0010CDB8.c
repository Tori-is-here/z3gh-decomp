/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 deci2Putchar(s32);
s32 func_0010CDB8(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg2 != 0) {
        deci2Putchar(arg2);
    }
    return 1;
}
