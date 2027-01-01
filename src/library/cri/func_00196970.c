/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00196970(u8 *arg0, u8 *arg1)
{
    u8 new_var;
    *((s32 *)(((u8 *)arg1) + 0)) = (s32)(*((s32 *)(((u8 *)arg0) + 0x10)));
    *((s32 *)(((u8 *)arg1) + 4)) = (s32)(*((s32 *)(((u8 *)arg0) + 0x1C)));
    *((s32 *)(((u8 *)arg1) + 8)) = (s32)(*((s32 *)(((u8 *)arg0) + 0x20)));
    *((s32 *)(((u8 *)arg1) + 0xC)) = (s32)(*((s32 *)(((u8 *)arg0) + 0x24)));
    *((s32 *)(((u8 *)arg1) + 0x10)) = (s32)(*((s32 *)(((u8 *)arg0) + 0x28)));
    *((s32 *)(((u8 *)arg1) + 0x14)) = (s32)(*((s32 *)(((u8 *)arg0) + 0x2C)));
    *((s32 *)(((u8 *)arg1) + 0x18)) = (s32)(*((s32 *)(((u8 *)arg0) + 0x14)));
    new_var = *((u8 *)(((u8 *)arg0) + 0x54));
    *((s16 *)(((u8 *)arg1) + 0x1E)) = 0;
    *((s16 *)(((u8 *)arg1) + 0x1C)) = (s16)((s8)new_var);
}
