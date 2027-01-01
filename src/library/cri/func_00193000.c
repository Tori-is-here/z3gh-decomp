/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018F170(void *, s32, s32 *);
s32 func_0019CF98(void *, s32);
void func_0017C8F8(s32, u8 *, s32);
s32 func_0018F248(void *, s32, s32, s32);
s32 func_0019CC70(void *, s32, s32 *, s32 *);
s32 func_00193000(void *a0, s32 a1, u8 *a2, s32 a3, s32 a4)
{
    s32 b[8];
    s32 c[4];
    s32 d[4];
    s32 r;
    s32 n0;
    s32 p0;
    s32 p1;
    s32 h;

    r = func_0018F170(a0, a1, b);
    if (r) {
        return r;
    }
    n0 = b[1];
    p0 = b[0];
    p1 = b[2];
    h = b[5];
    if (n0 + b[3] < a3) {
        return 0;
    }
    if (func_0019CF98(a0, a1)) {
        return 0;
    }
    if (n0 >= a3) {
        func_0017C8F8(p0, a2, a3);
    } else {
        func_0017C8F8(p0, a2, n0);
        func_0017C8F8(p1, a2 + n0, a3 - n0);
    }
    r = func_0018F248(a0, a1, a3, h);
    if (r) {
        return r;
    }
    if (a4 >= 0) {
        c[0] = a4;
        c[1] = p0;
        c[2] = a3;
        r = func_0019CC70(a0, a1, c, d);
        if (r) {
            return r;
        }
    }
    return 1;
}
