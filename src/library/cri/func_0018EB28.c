/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0016F5A0(s32, s32, s32);
s32 func_0018EB28(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 temp_v1;
    s32 var_v0;
    temp_v1 = arg2 - arg3;
    *((s32 *)(((u8 *)arg0) + 8)) = arg1;
    *((s32 *)(((u8 *)arg0) + 0)) = 0;
    *((s32 *)(((u8 *)arg0) + 0xC)) = temp_v1;
    if (temp_v1 <= 0) {
        return 0;
    }
    *((s32 *)(((u8 *)arg0) + 0x10)) = arg3;
    *((s32 *)(((u8 *)arg0) + 0x14)) = 0;
    var_v0 = func_0016F5A0(arg1, temp_v1, arg3);
    *((s32 *)(((u8 *)arg0) + 4)) = var_v0;
    return var_v0;
}
