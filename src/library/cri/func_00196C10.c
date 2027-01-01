/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00196C10(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3)
{
    s32 *new_var2;
    s32 new_var;
    u8 *new_var3;
    new_var = *((s32 *)(((u8 *)arg2) + 0x10));
    *((s32 *)(((u8 *)arg0) + 0)) = (s32)(*((s32 *)(((u8 *)arg2) + 0)));
    new_var2 = (s32 *)(((u8 *)arg0) + 0x20);
    *((s32 *)(((u8 *)arg0) + 4)) = (s32)(*((s32 *)(((u8 *)arg2) + 4)));
    *((s32 *)(((u8 *)arg0) + 8)) = (s32)(*((s32 *)(((u8 *)arg2) + 8)));
    *((s32 *)(((u8 *)arg0) + 0xC)) = (s32)(*((s32 *)(((u8 *)arg2) + 0xC)));
    *((s32 *)(((u8 *)arg0) + 0x14)) = (s32)new_var;
    new_var3 = ((u8 *)arg0) + 0x10;
    *((s32 *)new_var3) = arg1;
    *new_var2 = arg3;
}
