/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00191EA0(u8 *arg0, s32 arg1, s32 arg2)
{
    u8 *new_var;
    new_var = ((u8 *)arg0) + 0;
    *((s32 *)new_var) = arg1;
    *((s32 *)(((u8 *)arg0) + 4)) = arg2;
}
