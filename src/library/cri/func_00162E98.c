/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001619A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00162E98(u8 *arg0, s16 arg1, s16 arg2, s16 arg3)
{
    do {
        *((s16 *)(((u8 *)arg0) + 0x38)) = arg3;
    } while (0);
    *((s16 *)(((u8 *)arg0) + 0x34)) = arg1;
    *((s16 *)(((u8 *)arg0) + 0x36)) = arg2;
}
