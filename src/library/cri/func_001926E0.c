/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001926E0(u8 *arg0, s32 arg1)
{
    s32 var_a2;
    s32 var_v0;
    u8 *var_a0;
    u8 var_v1;
    var_a0 = arg0;
    var_a2 = 0;
    if (arg1 > 0) {
        do {
            var_v1 = *var_a0;
        loop_2:
            var_a0 += 1;
            var_v0 = 0;
            if (var_v1 == 0) {
                var_a2 += 1;
                if (var_a2 < arg1) {
                    var_v1 = *var_a0;
                    goto loop_2;
                }
                goto block_6;
            }
        } while (0);
    } else {
    block_6:
        var_v0 = 1;
    }
    return var_v0;
}
