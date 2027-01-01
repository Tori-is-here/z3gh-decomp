/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001914E0(s32, void *);
s32 func_001A1CE0(s32, s32);
s32 func_001A1DA8(s32);
void func_00191478(u8 *arg0)
{
    s32 temp_v0;

    temp_v0 = func_001A1CE0(arg0 + 0x94, *(s32 *)((u8 *)arg0 + 0x90));
    if (temp_v0 != 0) {
        func_001914E0(temp_v0, arg0);
        func_001A1DA8(temp_v0);
    }
}
