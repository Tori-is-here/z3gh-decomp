/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001705C8(s32);
void func_001706D8(s32 arg0, u8 *arg1)
{
    *(s32 *)((u8 *)arg1 + 0) = (s32)(arg0 + 0x10);
    *(s32 *)((u8 *)arg1 + 4) = func_001705C8(arg0 + 8);
}
