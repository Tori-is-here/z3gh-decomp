/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018F188(u8 *, s32, s32 *);
void func_001954F8(u8 *arg0, s32 *arg1)
{
    s32 buf[8];

    if (func_0018F188(arg0, *(s32 *)(arg0 + 0x1C78), buf) != 0) {
        arg1[0] = 0;
        arg1[1] = 0;
    } else {
        arg1[0] = buf[0];
        arg1[1] = buf[1];
    }
}
