/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXB_SetAhxInSj(s32);
s32 func_00150120(s32);
void func_0015A2B0(u8 *arg0)
{
    ADXB_SetAhxInSj(*(s32 *)((u8 *)arg0 + 4));
    func_00150120(*(s32 *)((u8 *)arg0 + 4));
}
