/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_001A4430(u8 *arg0, s32 arg1, s32 arg2)
{
    u8 *new_var2;
    u8 *new_var;
    new_var = arg0;
    new_var2 = ((u8 *)new_var) + 0xC;
    *((s32 *)new_var2) = arg2;
    do {
    } while (0);
    *((s32 *)(((u8 *)arg0) + 8)) = arg1;
}
