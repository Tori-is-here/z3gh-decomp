/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00171F28();
s32 func_00171FC0();
s32 func_001A43D0(s32);
s32 memset(s32 *, s32, s32);
extern s32 D_003DEC20;
void func_001A4068(void)
{
    memset(&D_003DEC20, 0, 0x4A8);
    *(s32 *)((u8 *)(&D_003DEC20) + 4) = 8;
    func_001A43D0(1);
    func_00171F28();
    func_00171FC0();
}
