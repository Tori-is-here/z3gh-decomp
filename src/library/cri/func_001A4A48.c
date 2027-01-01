/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A5548(s32);
s32 memset(s32 *, s32, s32);
extern s32 D_003DF0C8;
void func_001A4A48(void)
{
    memset(&D_003DF0C8, 0, 0x24C);
    *(s32 *)((u8 *)(&D_003DF0C8) + 8) = 8;
    func_001A5548(0);
}
