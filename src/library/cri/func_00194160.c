/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00182850(s32, s32, s32);
u32 func_00194160(u8 *arg0, s32 arg1, u32 arg2)
{
    s32 temp_a2;
    s32 temp_s3;
    s32 var_a1;
    s32 var_s1;
    u32 temp_s0;
    s32 var_s2;
    u32 temp_s0_2;

    temp_s3 = *(*((s32 **)(((u8 *)arg0) + 0x1C70)));
    if (temp_s3 == 0) {
        return 0;
    }
    temp_s0 = 2;
    temp_s0 = arg2 >> temp_s0;
    temp_s0_2 = (temp_s0 >= 0x11U) ? (0x10U) : (temp_s0);
    var_s2 = 0;
    if (temp_s0_2 != 0) {
        var_s1 = arg1;
        var_a1 = 0;
        do {
            var_a1 = var_s2;
            var_s2 += 1;
            do {
                temp_a2 = var_s1;
            } while (0);
            var_s1 += 4;
            func_00182850(temp_s3, var_a1, temp_a2);
        } while (var_s2 < ((s32)temp_s0_2));
    }
    return temp_s0_2;
}
