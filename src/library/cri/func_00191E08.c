/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58();
s32 func_00191EA0();
s32 func_00191F78();
extern s32 D_003DEA7C;
s32 func_00191E08(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg0 != 0) {
        goto block_2;
    }
    func_00191EA0(&D_003DEA7C);
    goto block_6;
block_2:
    if (func_00191F78() == 0) {
        goto block_5;
    }
    return func_00191D58(0, 0xFF000101);
block_5:
    func_00191EA0(arg0 + 0x98C, arg1, arg2);
block_6:
    return 0;
}
