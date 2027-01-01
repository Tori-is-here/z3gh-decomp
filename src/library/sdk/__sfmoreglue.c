/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/kfiv_findfp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libc/stdio/findfp.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

void *__sfmoreglue(void *ptr, int n)
{
    int sz;
    char *p;
    char *body;
    sz = n * 0x58;
    p = (char *)_malloc_r(ptr, sz + 0xC);
    if (p == 0) {
        return 0;
    }
    body = p + 0xC;
    *(int *)(p + 0x4) = n;
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x8) = (int)body;
    memset(body, 0, sz);
    return p;
}
