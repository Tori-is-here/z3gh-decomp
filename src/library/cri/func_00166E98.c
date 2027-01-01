/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern void (*dtx_urpc_fn[64])(int object, int *data, unsigned int D_00412850);
s32 sprintf_00127DD8();
extern s32 D_003C8634;
extern s32 D_0041A970;
void func_00166E98(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    s32 var_a1;
    s32 var_a3;
    s8 *temp_v1;
    var_a3 = arg3;
    var_a1 = 0;
    if (arg2 > 0) {
        do {
            var_a3 = -0x56;
            temp_v1 = arg1 + var_a1;
            var_a1 += 1;
            *temp_v1 = -0x56;
        } while (var_a1 < arg2);
    }
    temp_v1 = &D_0041A970;
    sprintf_00127DD8(arg1, temp_v1, D_003C8634, var_a3, arg4, arg5, arg6, arg7);
    D_003C8634 += 1;
}
