/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 on;
    u8 pad[0x10];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} SfdCfg_x0018F520;
typedef struct {
    u8 pad[0xC];
    s32 fC;
    u8 pad2[0x10];
    s32 f20;
    s32 f24;
} SfdDst_x0018F520;
typedef struct {
    u8 pad[0x14C];
    s32 f14C;
} SfdCC0_x0018F520;
SfdCfg_x0018F520 *func_00193D78(s32);
void func_001913C0(s32);
void func_00193CD0(s32);
s32 func_00193CD8(s32, SfdDst_x0018F520 *, SfdCfg_x0018F520 *);
s32 func_00193C28(s32 a0)
{
    SfdCfg_x0018F520 *c;
    SfdDst_x0018F520 *d;
    SfdCC0_x0018F520 *h;
    s32 r;

    c = func_00193D78(a0);
    if (c == 0) {
        return 0;
    }
    if (c->on == 0) {
        return 0;
    }
    d = *(SfdDst_x0018F520 **)(a0 + 0x1C2C);
    func_001913C0(a0);
    func_00193CD0(a0);
    h = (SfdCC0_x0018F520 *)(a0 + 0xCC0);
    r = func_00193CD8(a0, d, c);
    if (r != 0) {
        return r;
    }
    d->f20 = c->f1C;
    d->f24 = c->f20;
    h->f14C = c->f14;
    d->fC = c->f18;
    return 0;
}
