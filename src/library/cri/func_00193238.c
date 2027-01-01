/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0017E840(s32);
s32 func_0018F6A0(void *, s32);
s32 func_00193380(void *, s32);
void func_00193140(void *, s32);
void func_001933D0(void *, s32 *);
s32 func_00193238(u8 *a0, s32 a1, s32 a2, s32 a3)
{
    s32 *s;
    u8 *e;
    s32 h;
    s32 lim;
    s32 k;
    s32 buf[4];
    s = (s32 *)(a0 + 0x1C24);
    e = (u8 *)s[2];
    h = s[4];
    lim = *((s32 *)(a0 + 0x28));
    if (a2 >= 4) {
        k = func_0017E840(a1);
        if (k == 0x80000) {
            if (s[8] < 0) {
                s[8] = func_0018F6A0(a0, h) + 4;
            }
            *((s32 *)(e + 0x30)) = 1;
        } else if (k != 0) {
            *((s32 *)(e + 0x30)) = 0;
        }
    } else {
        k = 0;
    }
    if (func_00193380(a0, k)) {
        func_00193140(a0, 1);
        return 0;
    }
    do {
        if (a3 < 4) {
            func_001933D0(a0, buf);
            if (buf[0] != 0) {
                return 0;
            }
        }
        if (a2 >= lim) {
            return 1;
        }
        if (k != 0x10000) {
            return 1;
        }
        func_001933D0(a0, 0);
    } while (0);
    return 0;
}
