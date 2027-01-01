/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001803E8(s32, s32 *);
s32 func_00191D58(void *, s32);
void func_00180448(s32, s32 *, s32 *, s32 *);
s32 func_0019E0E8(void *, s32);
s32 func_0018F680(void *, s32);
void func_00196AF0(void *, s32, s32);
void func_00196C10(void *, s32, s32, s32);
s32 func_00196C48(void *, void *);
s32 func_001969C0(u8 *a0, s32 a1, s32 a2, s32 a3)
{
    u8 *s;
    u8 *t;
    s32 b[4];
    s32 m;
    s32 v;

    s = a0 + 0x90C;
    t = *(u8 **)(a0 + 0x1C70);
    if (*(s32 *)(s + 0x10) != 0) {
        return 0;
    }
    if (func_001803E8(a1, b)) {
        return func_00191D58(a0, 0xFF000F16);
    }
    func_00180448(a1, &b[1], &b[2], &b[3]);
    if (func_0019E0E8(a0, 0x3C) == 0) {
        *(s32 *)(t + 0x114) = 0;
    } else {
        m = func_0018F680(a0, 1);
        v = b[3];
        if (v == -1) {
            v = b[1];
            b[3] = v;
        }
        if (v >= m) {
            v = m;
        }
        *(s32 *)(t + 0x114) = v;
    }
    func_00196AF0(a0, b[0], a3);
    func_00196C10(s, b[0], a2, b[1]);
    return func_00196C48(a0, s);
}
