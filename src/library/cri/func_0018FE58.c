/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_0018FE58(s32 arg0, s32 arg1, s32 arg2)
{
    u8 *new_var2;
    s32 new_var;
    new_var = arg2;
    new_var2 = (u8 *)(arg0 + (arg1 * 0x74));
    *((s32 *)(new_var2 + 0x128C)) = new_var;
}
