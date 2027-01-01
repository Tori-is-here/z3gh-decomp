/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0017C8F8(s32, s32, s32);
s32 func_00191478(void *);
void func_001907E0(s32 arg0, s32 arg1, u8 *arg2)
{
    s32 temp_s0;

    temp_s0 = (arg1 < 0x801) ? arg1 : 0x800;
    func_0017C8F8(arg2 + 0x94, arg0, temp_s0);
    *(s32 *)((u8 *)arg2 + 0x90) = temp_s0;
    func_00191478(arg2);
}
