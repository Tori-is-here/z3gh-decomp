/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memcpy(s32, s32, s32);
void func_00197F30(u8 *arg0, u8 *arg1)
{
    memcpy(*(s32 *)((u8 *)arg0 + 0), *(s32 *)((u8 *)arg1 + 0), *(s32 *)((u8 *)arg1 + 4));
    *(s32 *)((u8 *)arg0 + 4) = (s32) * (s32 *)((u8 *)arg1 + 4);
}
