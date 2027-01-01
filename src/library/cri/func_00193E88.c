/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* SFD_SetMpvParaTbl: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00350150.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern struct S24 {
    int w[9];
} D_0044A988;
extern int D_0044A9B0[];
extern int D_0044A9B8[];
void func_00193E88(struct S24 *src, int *b, int *c)
{
    int i, n;
    D_0044A988 = *src;
    D_0044A988.w[4] = 0;
    D_0044A988.w[8] = 0;
    for (i = 0; i < 2; i++)
        D_0044A9B0[i] = (b[i] + 0x3F) & -0x40;
    n = src->w[7];
    for (i = 0; i < 0x10; i++) {
        if (i < n)
            D_0044A9B8[i] = (c[i] + 0x3F) & -0x40;
        else
            D_0044A9B8[i] = 0;
    }
}
