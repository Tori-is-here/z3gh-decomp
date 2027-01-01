/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_001805B8(s32, s32, s32);
s32 func_0016FCD8(s32, s32, s32);
s32 func_001805F8(s32, s32);
s32 func_00195968(void *, s32, s32, s32);
void func_001958E8(void *, s32);
void func_001805D0(s32, s32, void *);
s32 func_001802E0(s32, void *);
s32 func_00191D58(void *, s32);
void func_00195BD0(void *, void *, s32, s32 *, s32);
void func_00195E50(void *, void *, s32);
void func_001961A8(void *, void *, s32, s32);
void func_00196748(void *, void *);
void func_00196828(void *, void *);
s32 func_001969C0(void *, s32, void *, s32);
s32 func_00195A08(u8 *a0, s32 a1, s32 a2, s32 a3)
{
    u8 *s;
    s32 h;
    u8 *q;
    s32 *p;
    s32 t;
    s32 v;
    s32 n;
    s32 r;
    s32 buf[4];

    s = *(u8 **)(a0 + 0x1C70);
    h = *(s32 *)s;
    p = (s32 *)(s + 0xF2C);
    q = s + 0x8C;
    func_001805B8(h, p[3], p[2]);
    t = func_0016FCD8(a2, 0, 1);
    v = func_001805F8(h, a2);
    n = func_0016FCD8(a2, 0, 1);
    n -= t;
    r = func_00195968(a0, v, n, 0xFF000F04);
    func_001958E8(a0, n);
    if (r) {
        return r;
    }
    func_001805D0(h, 0, s + 0xF3C);
    if (func_001802E0(h, q) != 0) {
        return func_00191D58(a0, 0xFF000F05);
    }
    if (*(s32 *)(s + 0x10C) != *(s32 *)(q + 0x30)) {
        *(s32 *)(s + 0x10C) = *(s32 *)(q + 0x30);
        *(s32 *)(s + 0x110) = 1;
    } else {
        *(s32 *)(s + 0x110) = 0;
    }
    func_00195BD0(a0, q, a1, buf, *(s32 *)(s + 0x110));
    if (a3 == 0) {
        return 0;
    }
    func_00195E50(a0, q, *(s32 *)(s + 0x110));
    func_001961A8(a0, q, buf[0], *(s32 *)(s + 0x110));
    func_00196748(a0, q);
    func_00196828(a0, q);
    return func_001969C0(a0, h, q, a1);
}
