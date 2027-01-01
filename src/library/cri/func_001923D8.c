/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018F188(u8 *, s32, s32 *);
s32 func_001923D8(u8 *p, s32 *o1, s32 *o2, s32 a3, s32 *o3)
{
    s32 buf[8];
    s32 r = func_0018F188(p, *(s32 *)(p + 0x1C34), buf);
    if (r != 0) {
        return r;
    }
    *o2 = buf[1];
    *o1 = buf[0];
    *o3 = buf[1] + buf[3];
    return 0;
}
