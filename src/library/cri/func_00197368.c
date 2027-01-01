/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00197368(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    u8 *temp_a0;

    temp_a0 = arg0 + 0x9A0;
    *arg3 = *(s32 *)((u8 *)temp_a0 + 0xAC);
    *arg2 = *(s32 *)((u8 *)temp_a0 + 0xA8);
}
