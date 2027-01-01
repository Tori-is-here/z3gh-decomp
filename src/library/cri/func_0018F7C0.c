/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_0018F7C0(s32 arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;
    u8 *temp_a0;

    temp_a0 = arg0 + (arg1 * 0x74) + 0x1290;
    temp_v0 = *(s32 *)((u8 *)temp_a0 + 0x24);
    if (temp_v0 >= 0) {
        *(s32 *)((u8 *)temp_a0 + 0x24) = (s32)(temp_v0 + arg2);
    }
}
