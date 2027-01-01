/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ADXT_Create(s32, s32, s32);
s32 func_00160A30(s32, s32);
s32 func_0018DC90();
s32 func_0019C5C0();
s32 func_0018DC20(u8 *arg0)
{
    s32 var_v0;
    s32 var_v0_2;

    if (func_0019C5C0() != 1) {
        var_v0_2 =
            ADXT_Create(*(s32 *)((u8 *)arg0 + 0xC), *(s32 *)((u8 *)arg0 + 0x18), *(s32 *)((u8 *)arg0 + 0x14));
    } else {
        var_v0_2 = func_0018DC90();
    }
    var_v0 = 0;
    if (var_v0_2 != 0) {
        func_00160A30(var_v0_2, 0);
        var_v0 = var_v0_2;
    }
    return var_v0;
}
