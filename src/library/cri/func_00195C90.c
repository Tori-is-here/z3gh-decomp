/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00195C90(u8 *arg0)
{
    u8 *temp_v0;
    do {
        temp_v0 = arg0 + 0xC;
        *((s32 *)(((u8 *)arg0) + 8)) = 0;
        *((s32 *)(((u8 *)arg0) + 0)) = 0;
        *((s32 *)(((u8 *)arg0) + 4)) = 0;
        temp_v0++;
        temp_v0--;
        *((s32 *)(((u8 *)temp_v0) + 4)) = 0;
        *((s32 *)(((u8 *)temp_v0) + 8)) = -1;
    } while (0);
    *((s32 *)(((u8 *)arg0) + 0xC)) = -1;
}
