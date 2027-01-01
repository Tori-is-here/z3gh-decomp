/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    void *p;
} Sub_A520;
void func_0018EE58(u8 *, s32, s32);
void func_0018EC28(u8 *a0, u8 *a1, s32 *a2, s32 *a3, s32 n)
{
    s32 x, y;
    u8 *e;
    Sub_A520 *q;
    s32 i;

    a2 += n;
    a3 += n;
    e = a1 + n * 0x74;
    func_0018EE58(e, 1, *a3 != 0);
    x = *a2;
    y = *a3;
    q = (Sub_A520 *)(e + 0x10);
    q->a = x;
    q->b = y;
    q->c = 0;
    q->d = 0;
    q->p = a0 + 0x1620;
    for (i = 0; i < 16; i++) {
        *(s32 *)(a0 + 0x1620 + i * 0x5C) = 0;
    }
}
