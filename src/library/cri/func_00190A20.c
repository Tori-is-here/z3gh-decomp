/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00190AB8();
s32 func_00190A20(s32 arg0, s32 arg1, s32 arg2)
{
    if (func_00190AB8() != 0) {
        goto block_5;
    }
    if (func_00190AB8(arg0 + 2, arg1 - 2, arg2) == 0) {
        goto block_3;
    }
    return 1;
block_3:
    if (func_00190AB8(arg0 + 1, arg1 - 1, arg2) == 0) {
        goto block_7;
    }
block_5:
    return 1;
block_7:
    return func_00190AB8(arg0 + 3, arg1 - 3, arg2) != 0;
}
