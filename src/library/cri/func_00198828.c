/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001988C8(s32, s32, void **);
s32 func_00198EA0();
s32 func_00199070(s32, void *);
s32 func_00198828(s32 arg0, u8 **arg1)
{
    u8 sp[8];
    s32 temp_v0;
    u8 *temp_s2;
    u8 *temp_v1;

    temp_s2 = arg0 + 0xCC0;
    if (func_00198EA0(arg0) == -1) {
        *arg1 = NULL;
        return 0;
    }
    temp_v0 = func_00199070(arg0, sp);
    if (temp_v0 == 0) {
        *arg1 = NULL;
        return temp_v0;
    }
    func_001988C8(arg0, temp_v0, arg1);
    temp_v1 = *arg1;
    *(s32 *)((u8 *)temp_s2 + 0x270) = (s32) * (s32 *)((u8 *)temp_v1 + 0x14);
    *(s32 *)((u8 *)temp_s2 + 0x274) = (s32) * (s32 *)((u8 *)temp_v1 + 0x18);
    return 0;
}
