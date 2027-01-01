/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018EE58(s32, s32, s32);
s32 func_0018EE78(s32);
void func_0018EE08(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    int new_var;
    s32 temp_s0;
    new_var = arg0 + (arg3 * 0x74);
    temp_s0 = new_var;
    new_var = temp_s0 + 0x10;
    func_0018EE58(temp_s0, 3, 1);
    func_0018EE78(new_var);
}
