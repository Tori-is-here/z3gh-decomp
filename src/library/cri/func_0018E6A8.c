/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018E6E8();
s32 func_0019E0E8();
s32 func_0018E6A8(u8 *arg0)
{
    s32 temp_v1;
    s32 var_v0;

    var_v0 = func_0019E0E8(arg0, 6);
    temp_v1 = arg0 + 0x3194;
    if (var_v0 != 0) {
        *(s32 *)((u8 *)arg0 + 0x1DC4) = temp_v1;
        func_0018E6E8(temp_v1);
        var_v0 = 0;
    }
    return var_v0;
}
