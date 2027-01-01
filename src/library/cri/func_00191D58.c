/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191DC8();
extern s32 D_003DEA7C;
s32 func_00191D58(u8 *arg0, s32 arg1)
{
    s32 temp_v0;
    temp_v0 = 0;
    if (arg1 != 0) {
        if (arg0 == ((void *)0)) {
            func_00191DC8(&D_003DEA7C, arg1);
        } else {
            func_00191DC8(arg0 + 0x98C);
            temp_v0 = *((s32 *)(((u8 *)arg0) + 0x48));
            if (temp_v0 > 0) {
                *((s32 *)(((u8 *)arg0) + 0x48)) = (s32)(-temp_v0);
            }
        }
        temp_v0 = arg1;
    }
    return temp_v0;
}
