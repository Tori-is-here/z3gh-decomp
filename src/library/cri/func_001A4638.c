/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A3908(s32, s32, s32, s32);
void func_001A44C0(u8 *arg0, s32 arg1);
void func_001A4638(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    func_001A3908(*(s32 *)((u8 *)arg0 + 0x30), arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
    func_001A44C0(arg0, 0);
}
