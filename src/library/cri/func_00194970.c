/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00194970(u8 *arg0)
{
    u8 *new_var;
    if ((*((s32 *)((new_var = (u8 *)(arg0 + 0xDD8)) + 0x24))) != 0x7FFFFFFF) {
        *((s32 *)(((u8 *)arg0) + 0xDD8)) = 1;
    }
}
