/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001670E8(s8 *);
extern s32 D_003C863C;
extern s8 D_003C8640;
void func_001673C0(void)
{
    s32 temp_v0;
    s32 var_s1;
    s8 *var_s0;
    short new_var;
    temp_v0 = D_003C863C - 1;
    D_003C863C = temp_v0;
    if (temp_v0 == 0) {
        new_var = 1;
        var_s0 = &D_003C8640;
        var_s1 = 0xF;
        do {
            if ((*var_s0) == new_var) {
                func_001670E8(var_s0);
            }
            var_s1 -= 1;
            var_s0 += 0x44;
        } while (var_s1 >= 0);
    }
}
