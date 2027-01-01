/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191F78(void *);
s32 func_00191D58(void *, s32);
s32 func_0019ECE0(void *, s32 *, s32 *);
void func_00192010(s32 *);
void func_00192028(s32 *);
s32 func_00182BC8(s32, s32, s32);
s32 func_001901E8(u8 *a0, s32 *a1, s32 *a2, s32 *a3)
{
    s32 w;
    u8 *s;
    s32 r;
    s32 v;
    s32 i;
    s32 k;
    s32 d;
    s32 buf[4];

    if (func_00191F78(a0)) {
        return func_00191D58(0, 0xFF000162);
    }
    w = *(s32 *)(a0 + 0xE00);
    *a3 = 0;
    s = a0 + 0xCC0;
    r = func_0019ECE0(a0, a1, a2);
    v = 0;
    if (*(s32 *)(s + 0x158) == 0) {
        return r;
    }
    if (*a2 == 1) {
        return r;
    }
    func_00192010(buf);
    i = 0;
    k = *(s32 *)(s + 0x15C);
    while (i < 32) {
        i++;
        v = func_00182BC8(((s32 *)(s + 0x160))[k % 32], *a2, w);
        if (*a1 >= v) {
            break;
        }
        k--;
    }
    *a3 = k;
    d = *a1 - v;
    if (d < 0) {
        d = 0;
    }
    *a1 = d;
    func_00192028(buf);
    return r;
}
