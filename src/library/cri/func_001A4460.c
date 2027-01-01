/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A44C0();
void func_001A4460(s32 arg0, s32 arg1, s32 arg2)
{
    func_001A44C0(arg0, 0x64);
    *(s32 *)((u8 *)((arg1 * 4) + arg0) + 0x3C) = arg2;
}
