/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58();
void func_00198600(s32 arg0, u32 arg1)
{
    if (arg1 == 0) {
        goto block_5;
    }
    if (arg1 >= 0xFFFFFFFFU) {
        goto block_3;
    }
    if (arg1 >= 0xFFFFFFFDU) {
        goto block_6;
    }
block_3:
    func_00191D58(arg0, arg1);
    return;
block_5:
block_6:
    return;
}
