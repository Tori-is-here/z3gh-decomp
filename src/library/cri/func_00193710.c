/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 h;
    s32 m1;
    s32 m2;
} SfdSrc_x0018F008;
void func_0017E9F8(s32, s32 *, s32);
void func_00193710(s32 a0, s32 *o1, s32 *o2)
{
    SfdSrc_x0018F008 *s = *(SfdSrc_x0018F008 **)(a0 + 0x1C2C);
    s32 h = s->h;
    s32 buf[8];
    s32 i, m2, m1;

    i = 0;
    m2 = 0;
    m1 = 0;
    do {
        func_0017E9F8(h, buf, i);
        m2 = (buf[2] < m2) ? m2 : buf[2];
        m1 = (buf[3] < m1) ? m1 : buf[3];
    } while (++i < 3);
    s->m1 = m1;
    s->m2 = m2;
    *o1 = m2;
    *o2 = s->m1;
}
