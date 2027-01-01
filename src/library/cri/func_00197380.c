/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00197470(void *);
s32 func_0016FCD8(s32, s32, s32);
s32 func_00180228(s32, s32);
s32 func_00195968(void *, s32, s32, s32);
void func_001958E8(void *, s32);
void func_0019C2F0(void *, s32, s32);
s32 func_00197380(u8 *a0, s32 a1)
{
    u8 *s;
    s32 h;
    u8 *q;
    s32 t;
    s32 v;
    s32 n;
    s32 r;

    s = *(u8 **)(a0 + 0x1C70);
    h = *(s32 *)s;
    q = s + 0x8C;
    func_00197470(a0);
    t = func_0016FCD8(a1, 0, 1);
    v = func_00180228(h, a1);
    n = func_0016FCD8(a1, 0, 1);
    n -= t;
    r = func_00195968(a0, v, n, 0xFF000F07);
    func_001958E8(a0, n);
    if (r) {
        return r;
    }
    if (*(s8 *)(q + 0x58) == 0) {
        *(s32 *)(s + 0x164) = 1;
    }
    func_0019C2F0(a0, 1, *(s32 *)(q + 0x18));
    return 0;
}
