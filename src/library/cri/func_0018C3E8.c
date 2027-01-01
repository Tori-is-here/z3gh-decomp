/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void *func_00185CF8();
void func_0018C3E8(u8 *arg0, s32 arg1)
{
    u8 *temp_v0;

    temp_v0 = func_00185CF8();
    *(s32 *)((u8 *)arg0 + 0x60) = arg1;
    *(s32 *)((u8 *)temp_v0 + 0x24) = arg1;
}
