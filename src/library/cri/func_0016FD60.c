/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D8198;
extern s32 D_003D81A0;
s32 memset(s32 *, s32, s32);
void func_0016FD60(void)
{
    s32 temp_v0;

    temp_v0 = D_003D8198 - 1;
    D_003D8198 = temp_v0;
    if (temp_v0 == 0) {
        memset(&D_003D81A0, 0, 0xC00);
    }
}
