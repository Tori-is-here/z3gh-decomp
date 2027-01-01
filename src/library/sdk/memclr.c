/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libdma/kfiv_memclr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/memclr.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* libkernl.a member memclr.o (KFIV: not in ICO) */
#include "common.h"

void memclr(void *p, int n)
{
    unsigned char *c = p;
    int i;
    for (i = n - 1; i != -1; i--) {
        *c++ = 0;
    }
}
