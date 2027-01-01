/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00194AD8(s32, s32 *, s32 *, s32 *);
s32 func_00195270(s32, s32, s32, s32, s32 *);
s32 func_00194A60(s32 a0)
{
    s32 a, b, c, d;
    s32 r;

    do {
        r = func_00194AD8(a0, &a, &b, &c);
        if (r != 0) {
            break;
        }
        r = func_00195270(a0, a, b, c, &d);
        if (r != 0) {
            break;
        }
    } while (d != 0);
    return r;
}
