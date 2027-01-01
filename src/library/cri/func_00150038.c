/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0014E8F8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s8 D_003B7360;
void func_00150010(u8 *arg0);
void func_00150038(void)
{
    s32 var_s1;
    s8 *var_s0;

    var_s0 = &D_003B7360;
    var_s1 = 0xF;
    do {
        if (*var_s0 == 1) {
            func_00150010(var_s0);
        }
        var_s1 -= 1;
        var_s0 += 0x30;
    } while (var_s1 >= 0);
}
