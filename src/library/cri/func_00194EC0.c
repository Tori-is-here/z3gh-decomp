/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfmpv_CalcDistance: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00351108.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef struct {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    unsigned int fC;
} SfMpv;
unsigned int func_00194EC0(SfMpv *p, unsigned int v)
{
    unsigned int lo0 = p->f0;
    unsigned int r;
    if (v >= lo0 && v < lo0 + p->f4) {
        r = v - lo0;
    } else if (v >= p->f8 && v < p->f8 + p->fC) {
        r = (v - p->f8) + p->f4;
    } else {
        r = 0;
    }
    return r;
}
