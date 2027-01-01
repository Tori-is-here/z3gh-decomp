/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0015B110(s32);
void func_00160FF0(u8 *arg0, s8 arg1)
{
    s32 temp_v0;

    *(s8 *)((u8 *)arg0 + 0x98) = arg1;
    temp_v0 = *(s32 *)((u8 *)arg0 + 4);
    if (temp_v0 != 0) {
        func_0015B110(temp_v0);
    }
}
