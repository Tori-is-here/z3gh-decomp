/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001970C0(u8 *a0, s32 a1)
{
    s32 *p = (s32 *)(a0 + 0x9A0);
    s32 v;

    switch ((u32)a1) {
    case 1:
        v = p[2];
        break;
    case 2:
        v = p[3];
        break;
    case 3:
        v = p[4];
        break;
    default:
        return 1;
    }
    return v == 0;
}
