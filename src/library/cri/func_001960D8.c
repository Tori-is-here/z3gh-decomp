/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[11];
} Sfd2C_x001919D0;
typedef struct {
    u8 pad[0xC];
    s32 on;
    u8 pad2[0x20];
    s32 t;
    s32 y;
} SfdEv_x001919D0;
typedef struct {
    u8 pad[0x60];
    s32 base;
    u8 pad2[0x28];
    s32 lim;
} SfdCC0_x001919D0;
void func_0019F518(void *, s32 *, s32 *);
void func_001960D8(s32 a0, SfdEv_x001919D0 *a1)
{
    SfdCC0_x001919D0 *h = (SfdCC0_x001919D0 *)(a0 + 0xCC0);
    s32 x, y, v;

    func_0019F518((u8 *)a1 + 0x10, &x, &y);
    v = x - h->base;
    a1->on = 1;
    a1->t = v;
    a1->y = y;
    if (v >= h->lim) {
        *(Sfd2C_x001919D0 *)(a0 + 0xD28) = *(Sfd2C_x001919D0 *)&a1->on;
    }
}
