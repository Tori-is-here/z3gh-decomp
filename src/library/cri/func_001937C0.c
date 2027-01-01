/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 pad[0x18];
    s32 a;
    s32 b;
    s32 pad20;
    s32 c;
    s32 d;
} Sfd90C_x0018F0B8;
typedef struct {
    s32 h;
    s32 d;
    s32 c;
} SfdSrc_x0018F0B8;
void func_0017E988(s32, s32 *);
void func_0017E9F8(s32, s32 *, s32);
void func_001937C0(s32 a0)
{
    Sfd90C_x0018F0B8 *p = (Sfd90C_x0018F0B8 *)(a0 + 0x90C);
    SfdSrc_x0018F0B8 *s = *(SfdSrc_x0018F0B8 **)(a0 + 0x1C2C);
    s32 h = s->h;
    s32 buf[4];
    s32 buf2[8];

    func_0017E988(h, buf);
    if (buf[2] > 0) {
        p->a = buf[2];
    }
    func_0017E9F8(h, buf2, 1);
    if (buf2[4] != -1) {
        p->b = buf2[4];
    }
    if (p->c == -1) {
        p->c = s->c;
    }
    if (p->d == -1) {
        p->d = s->d;
    }
}
