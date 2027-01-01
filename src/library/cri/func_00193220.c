/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00193220(u8 *arg0)
{
    u8 *temp_v1;

    temp_v1 = *(u8 **)((u8 *)arg0 + 0x1C2C);
    *(s32 *)((u8 *)temp_v1 + 0x14) = (s32)(*(s32 *)((u8 *)temp_v1 + 0x14) + 1);
}
