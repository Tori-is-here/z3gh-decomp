/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 h;
    u8 pad[0x20];
    s32 a;
    s32 b;
} SfdIf_x001895D8;
s32 func_0019F110(s32);
void func_0018DDA0(void *, s32, s32 *, s32 *);
s32 func_0018DCE0(s32 a0, s32 *o1, s32 *o2)
{
    SfdIf_x001895D8 *s = *(SfdIf_x001895D8 **)(a0 + 0x1CB4);
    s32 h = s->h;
    u8 *q = (u8 *)a0 + 0xFA0;
    s32 x, y;

    if (func_0019F110(a0) == 0) {
        return 0;
    }
    if (*(s32 *)(a0 + 0x48) == 4) {
        func_0018DDA0(q, h, &x, &y);
        if (s->a < x) {
            s32 ty = y;
            s->a = x;
            s->b = ty;
        }
    }
    *o1 = s->a;
    *o2 = s->b;
    return 0;
}
