/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001912F0(s32, s32);
s32 func_00191428();
void func_001912B0(s32 arg0)
{
    s32 temp_v0;

    temp_v0 = func_00191428();
    if (temp_v0 != 0) {
        func_001912F0(temp_v0, arg0 + 0x78);
    }
}
