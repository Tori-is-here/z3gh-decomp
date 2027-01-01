/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_001A48D0(u8 *arg0, s32 arg1, s32 arg2)
{
    u8 *new_var;
    new_var = (u8 *)(arg0 + 0x5C);
    do {
        *((s32 *)(new_var + 4)) = arg2;
        *((s32 *)(((u8 *)arg0) + 0x5C)) = arg1;
    } while (0);
}
