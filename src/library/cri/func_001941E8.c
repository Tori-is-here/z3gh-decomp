/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00182738(s32, s32, s32);
void func_001941E8(u8 *arg0, s32 *arg1, s32 arg2)
{
    s32 *var_s0;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s2;
    s32 var_s1;

    temp_s2 = **(s32 **)((u8 *)arg0 + 0x1C70);
    if (temp_s2 != 0) {
        var_s1 = 0;
        if (arg2 > 0) {
            var_s0 = arg1;
            do {
                temp_a2 = *var_s0;
                var_s0 += 1;
                temp_a1 = var_s1;
                var_s1 += 1;
                func_00182738(temp_s2, temp_a1, temp_a2);
            } while (var_s1 < arg2);
        }
    }
}
