/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32, s32);
s32 func_00191F78();
s32 func_0019DF20(s32, s32, s32);
s32 func_0018FEE8(s32 arg0)
{
    if (func_00191F78() != 0) {
        return func_00191D58(0, 0xFF000161, 1);
    }
    func_0019DF20(arg0, 0x31, 1);
    return 0;
}
