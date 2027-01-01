/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0014E8F8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00150100(u8 *arg0, s32 arg1)
{
    *(s32 *)((u8 *)arg0 + 0xC4) = arg1;
    *(s32 *)((u8 *)arg0 + 0xC8) = (s32)(arg1 / 1536);
}
