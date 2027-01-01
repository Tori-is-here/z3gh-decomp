/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001619A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00162FA0(u8 *arg0)
{
    if (*(s32 *)((u8 *)arg0 + 0xC) == 0) {
        *(s32 *)((u8 *)arg0 + 0x10) = 0;
        *(s32 *)((u8 *)arg0 + 0xC) = 1;
    }
}
