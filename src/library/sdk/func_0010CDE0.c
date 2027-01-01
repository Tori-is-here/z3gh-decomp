/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 serialPutchar(s32);
s32 func_0010CDE0(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg2 != 0) {
        serialPutchar(arg2);
    }
    return 1;
}
