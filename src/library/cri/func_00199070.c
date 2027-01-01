/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00192010(void *);
s32 func_00192028(void *);
s32 func_00199310(s32 *, s32 *);
s32 *func_00199070(u8 *arg0, s32 *arg1)
{
    u8 sp[8];
    u8 *var_s0;
    s32 *var_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_s4;
    u8 *temp_s3;

    var_s2 = NULL;
    var_s4 = 0;
    func_00192010(sp);
    temp_s3 = *(u8 **)((u8 *)arg0 + 0x1C70);
    temp_v0 = *(s32 *)((u8 *)temp_s3 + 0x168);
    var_s0 = temp_s3 + 0x16C;
    *arg1 = 0;
    if (temp_v0 > 0) {
        var_s1 = temp_v0;
        do {
            temp_v0_2 = *(s32 *)var_s0;
            if (temp_v0_2 != 2) {
                if (temp_v0_2 == 4) {
                    goto block_5;
                }
            } else {
            block_5:
                var_s4 += 1;
                var_s2 = (func_00199310(var_s2, (s32 *)var_s0) != 0) ? (s32 *)var_s0 : var_s2;
            }
            var_s1 -= 1;
            var_s0 += 0xDC;
        } while (var_s1 != 0);
    }
    if ((var_s4 == 1) && (*(s32 *)((u8 *)temp_s3 + 0x7C) != 0)) {
        *arg1 = var_s4;
    }
    func_00192028(sp);
    return var_s2;
}
