/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00112700(s32);
s32 func_001670E8(s32);
extern s32 D_003D8F84;
extern s32 D_003D8F8C;
extern s32 D_003D9218;
s32 func_001673C0();
void func_00171108(void)
{
    s32 temp_v0;

    temp_v0 = D_003D8F84 - 1;
    D_003D8F84 = temp_v0;
    if (temp_v0 == 0) {
        func_001670E8(D_003D9218);
        D_003D9218 = 0;
        if (D_003D8F8C != 0) {
            func_00112700(D_003D8F8C);
            D_003D8F8C = 0;
        }
        func_001673C0();
    }
}
