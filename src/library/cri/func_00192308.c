/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001923D8(void *, s32 *, s32 *, s32, s32 *);
s32 func_00192460(void *, s32, s32, s32 *, s32);
s32 func_00192440(void *, s32);
s32 func_00192308(u8 *a0)
{
    s32 r;
    s32 n;
    s32 h;
    s32 b0, b1, b2, b3;

    r = 0;
    n = 0;
    h = *(s32 *)(a0 + 0x28);
    while (n <= 0x7FFFFFFE) {
        r = func_001923D8(a0, &b0, &b1, h, &b2);
        if (r) {
            break;
        }
        r = func_00192460(a0, b0, b1, &b3, b2);
        if (r) {
            break;
        }
        if (b3 == 0) {
            break;
        }
        r = func_00192440(a0, b3);
        if (r) {
            break;
        }
        n += b3;
    }
    return r;
}
