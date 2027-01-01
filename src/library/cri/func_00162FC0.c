/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001619A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memset(void *, s32, s32);
void func_00162FC0(u8 *arg0)
{
    *(s32 *)((u8 *)arg0 + 0xC) = 0;
    memset(arg0 + 0x28, 0, 8);
}
