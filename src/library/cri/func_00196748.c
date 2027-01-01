/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[8];
} B32;
void func_0019F518(void *, s32 *, s32 *);
void func_00196748(u8 *a0)
{
    s32 *p;
    B32 b;
    s32 x20;
    s32 x24;

    p = (s32 *)(a0 + 0xCFC);
    if (p[0] != 0) {
        return;
    }
    b = *(B32 *)(a0 + 0xCDC);
    b.w[6] = 0;
    func_0019F518(&b, &x20, &x24);
    *(B32 *)(a0 + 0xD00) = b;
    p[9] = x20;
    p[10] = x24;
    p[0] = 1;
}
