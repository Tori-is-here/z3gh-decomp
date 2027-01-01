/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 on;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} SfdCfg_x0018F150;
typedef struct {
    s32 h;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 pad[3];
    s32 f20;
    s32 f24;
} SfdSrc_x0018F150;
typedef struct {
    u8 pad[0x18];
    s32 f18;
    s32 f1C;
} Sfd90C_x0018F150;
typedef struct {
    u8 pad[0x14C];
    s32 f14C;
    s32 f150;
} SfdCC0_x0018F150;
SfdCfg_x0018F150 *func_00193D78(s32);
void func_00193858(s32 a0)
{
    SfdCfg_x0018F150 *c;
    SfdSrc_x0018F150 *s;
    SfdCC0_x0018F150 *h;
    Sfd90C_x0018F150 *p;

    c = func_00193D78(a0);
    if (c == 0) {
        return;
    }
    s = *(SfdSrc_x0018F150 **)(a0 + 0x1C2C);
    p = (Sfd90C_x0018F150 *)(a0 + 0x90C);
    h = (SfdCC0_x0018F150 *)(a0 + 0xCC0);
    if (s->f10 == 0x7FFFFFFF) {
        return;
    }
    h->f150 = s->f10 - c->f18;
    if (c->on != 0) {
        return;
    }
    c->f4 = p->f18 * 50;
    c->f8 = p->f1C;
    c->fC = s->f4;
    c->f10 = s->f8;
    c->f14 = h->f14C;
    c->f18 = s->fC;
    c->f1C = s->f20;
    c->f20 = s->f24;
}
