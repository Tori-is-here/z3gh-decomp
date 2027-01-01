/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_0018F148(s32 arg0, s32 arg1, s32 *arg2)
{
    int new_var;
    new_var = arg1 * 0x74;
    *arg2 = *((s32 *)(((u8 *)(arg0 + new_var)) + 0x1294));
}
