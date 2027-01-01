/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_0016FED8(u8 *arg0, s32 arg1, s32 arg2)
{
    u8 *new_var;
    new_var = 0x28 + ((u8 *)arg0);
    do {
        *((s32 *)(((u8 *)arg0) + 0x2C)) = arg2;
        *((s32 *)new_var) = arg1;
    } while (0);
}
