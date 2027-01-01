/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191478(s32);
s32 func_00191A98(s32);
s32 func_001912F0(s32, s32);
s32 func_00191428();
void func_001913C0(s32 arg0)
{
    s32 temp_s0;
    s32 temp_v0;

    temp_s0 = arg0 + 0x78;
    temp_v0 = func_00191428();
    if (temp_v0 != 0) {
        func_001912F0(temp_s0, temp_v0);
        func_00191478(temp_s0);
        func_00191A98(arg0);
    }
}
