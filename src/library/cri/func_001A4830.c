/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00171F78(s32);
void func_001A44C0(u8 *arg0, s32 arg1);
void func_001A4638(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_001A4830(s32 arg0, s32 arg1)
{
    u32 temp_s0;

    temp_s0 = arg1 & 0xFF;
    func_00171F78(arg1);
    func_001A44C0(arg0, 0);
    func_001A4638(arg0, 0, temp_s0 >> 1, temp_s0);
}
