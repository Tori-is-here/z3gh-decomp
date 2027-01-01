/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00192010(void *);
s32 func_00192028(void *);
s32 func_00190128(s32 arg0, s32 *arg1, s32 *arg2)
{
    u8 sp[8];
    s32 temp_v1;
    int new_var;
    s32 var_s3;
    u8 *temp_s0;
    temp_s0 = arg0 + 0xCC0;
    func_00192010(sp);
    if (((*((s32 *)(((u8 *)temp_s0) + 0x1E8))) - (*((s32 *)(((u8 *)temp_s0) + 0x1EC)))) <= 0) {
        var_s3 = 0;
        *arg1 = -1;
    } else {
        var_s3 = 1;
        *arg2 = *((s32 *)(((u8 *)temp_s0) + 0x1E0));
        temp_v1 = *((s32 *)(((u8 *)temp_s0) + 0x1EC));
        new_var = (s32)((temp_v1 < 0) ? (temp_v1 + 0x1F) : (temp_v1));
        *arg1 = *((s32 *)(((u8 *)(((temp_v1 - ((new_var >> 5) << 5)) * 4) + temp_s0)) + 0x1F0));
        *((s32 *)(((u8 *)temp_s0) + 0x1EC)) = (s32)((*((s32 *)(((u8 *)temp_s0) + 0x1EC))) + 1);
    }
    func_00192028(sp);
    return var_s3;
}
