/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 __divdi3();
extern s64 D_003DF320;
void func_001A6470(s64 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    __divdi3(arg0 * 0xF4240, D_003DF320, arg2, arg3);
    __asm__ __volatile__("");
}
