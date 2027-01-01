/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00195950(void *);
void func_001803E8(s32, s32 *);
s32 func_0018F6C0(void *, s32);
s32 func_0018F680(void *, s32);
s32 func_001A0890(void *, s32);
s32 func_00194888(u8 *a0)
{
    u8 *s;
    s32 h;
    s32 *p;
    s32 buf[2];
    s32 f;
    s32 x;

    s = *(u8 **)(a0 + 0x1C70);
    h = *(s32 *)s;
    p = (s32 *)(a0 + 0x78);
    if (func_00195950(a0) == 1) {
        return 1;
    }
    if (p[0] != 0 && p[0x7C / 4] == 0) {
        return 1;
    }
    func_001803E8(h, buf);
    if (buf[0] == 0x3FFFF) {
        return 1;
    }
    if (func_0018F6C0(a0, 1) >= *(s32 *)(s + 0x114)) {
        return 1;
    }
    f = func_001A0890(a0, 1) == 0;
    x = func_0018F6C0(a0, f);
    if (x < func_0018F680(a0, f)) {
        return 0;
    }
    return 1;
}
