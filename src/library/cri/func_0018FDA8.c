/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A07E0(s32, s32, s32, s32, s32);
s32 func_0018FDA8(u8 *p, s32 idx, s32 a2)
{
    u8 *base;
    s32 *t;
    s32 r;

    base = p + 0x1280;
    r = 0;
    t = (s32 *)(base + idx * 116);
    if (t[1] == 0) {
        r = func_001A07E0((s32)p, t[19], 12, a2, 0);
    }
    ((s32 *)p)[17] = 1;
    return r;
}
