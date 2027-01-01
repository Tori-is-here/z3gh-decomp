/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00191A98(s32 arg0)
{
    u8 *temp_a0;
    u8 *temp_a1;

    temp_a1 = arg0 + 0x98;
    temp_a0 = arg0 + 0x90C;
    *(s32 *)((u8 *)temp_a0 + 0x24) = (s32) * (s32 *)((u8 *)temp_a1 + 4);
    *(s32 *)((u8 *)temp_a0 + 0x28) = (s32) * (s32 *)((u8 *)temp_a1 + 8);
    *(s32 *)((u8 *)temp_a0 + 0x2C) = (s32) * (s32 *)((u8 *)temp_a1 + 0xC);
}
