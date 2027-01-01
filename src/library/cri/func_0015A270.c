/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXB_SetAhxDecSmpl(s32);
s32 func_00150100(s32, s32);
void func_0015A270(u8 *arg0, s32 arg1)
{
    *(s32 *)((u8 *)arg0 + 0x38) = arg1;
    ADXB_SetAhxDecSmpl(*(s32 *)((u8 *)arg0 + 4));
    func_00150100(*(s32 *)((u8 *)arg0 + 4), arg1);
}
