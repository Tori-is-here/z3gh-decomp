/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191F78(s32);
void func_00191D58(s32, s32);
s32 func_001991B8(s32);
s32 func_001942D0(s32 a0)
{
    if (func_00191F78(a0) != 0) {
        func_00191D58(0, 0xFF000183);
        return 0;
    }
    return func_001991B8(a0);
}
