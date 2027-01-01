/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memset(s32 *, s32, s32);
extern s32 D_003D3C78;
extern s32 D_003D3C80;
void func_0016F010(void)
{
    s32 temp_v0;

    temp_v0 = D_003D3C78 - 1;
    D_003D3C78 = temp_v0;
    if (temp_v0 == 0) {
        memset(&D_003D3C80, 0, 0x480);
    }
}
