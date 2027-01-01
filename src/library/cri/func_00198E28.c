/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

u8 *func_00198E28(u8 *arg0, s32 arg1)
{
    s32 temp_a2;
    s32 var_a3;
    u8 *temp_v0;
    u8 *var_a0;
    u8 *var_v0;
    u8 *var_v1;
    temp_v0 = *((u8 **)(((u8 *)arg0) + 0x1C70));
    var_a3 = 0;
    temp_a2 = *((s32 *)(((u8 *)temp_v0) + 0x168));
    var_v1 = temp_v0 + 0x16C;
    if (temp_a2 > 0) {
        var_a0 = arg0 + 0x1620;
    loop_2:
        var_v0 = var_a0;

        var_a0 += 0x5C;
        if (var_v1 != arg1) {
            var_a3 += 1;
            var_v1 += 0xDC;
            if (var_a3 >= temp_a2) {
                goto block_4;
            }
            goto loop_2;
        }
    } else {
    block_4:
        var_v0 = (void *)0;
    }
    var_a0 = var_v0;
    return var_a0;
}
