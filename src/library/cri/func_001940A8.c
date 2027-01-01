/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00182738(s32, s32, s32);
s32 func_00191D58(void *, s32);
s32 func_00191F78();
void func_001940A8(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 var_v1;

    var_v1 = 0;
    if (arg0 == NULL) {
        goto block_5;
    }
    if (func_00191F78(arg0) == 0) {
        goto block_4;
    }
    func_00191D58(NULL, 0xFF000181);
    return;
block_4:
    var_v1 = **(s32 **)((u8 *)arg0 + 0x1C70);
block_5:
    if (func_00182738(var_v1, arg1, ((arg1 ^ 5) != 0) ? arg2 : 0) == 0) {
        goto block_8;
    }
    func_00191D58(arg0, 0xFF000F12);
    return;
block_8:
    return;
}
