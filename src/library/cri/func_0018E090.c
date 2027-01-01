/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018E128(s32, s32, s32, s32);
void func_0018E090(u8 *arg0, s32 arg1)
{
    s32 temp_a3;
    u8 *temp_v1;
    u8 *new_var;
    temp_v1 = *((u8 **)(((u8 *)arg0) + 0x1CB4));
    *((s32 *)(((u8 *)temp_v1) + 0x2C)) = arg1;
    new_var = arg0 + 0xFA0;
    temp_a3 = *((s32 *)(((u8 *)temp_v1) + 0));
    if ((arg1 != 0) || ((*((s32 *)(((u8 *)arg0) + 0x50))) != 1)) {
        func_0018E128(temp_a3, new_var, arg1, temp_a3);
    }
}
