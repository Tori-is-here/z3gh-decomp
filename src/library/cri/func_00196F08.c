/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00196F08(u8 *a0, s32 x)
{
    s32 m = *(s32 *)(*(u8 **)(a0 + 0x1C70) + 0x74);
    s32 r = 0;

    switch ((u32)m) {
    case 4:
        break;
    case 2:
        if (x == 2 || x == 3) {
            r = 1;
        }
        break;
    case 3:
        r = (x == m);
        break;
    }
    return r;
}
