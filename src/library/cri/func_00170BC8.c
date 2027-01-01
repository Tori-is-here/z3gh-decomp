/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001673C0();
extern s32 D_003D8F7C;
void func_00170BC8(void)
{
    s32 temp_v0;

    temp_v0 = D_003D8F7C - 1;
    D_003D8F7C = temp_v0;
    if (temp_v0 == 0) {
        func_001673C0();
    }
}
