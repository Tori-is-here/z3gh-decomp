/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memset(s32 *, s32, s32);
extern s32 D_003A30E0;
extern s32 D_0042CCA8;
s32 func_00112BF0(void)
{
    D_003A30E0 = -1;
    memset(&D_0042CCA8, 0, 4);
    return 0;
}
