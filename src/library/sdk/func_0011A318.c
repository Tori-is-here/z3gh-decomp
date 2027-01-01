/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int n, m;
    unsigned char *a, *b;
    unsigned char x[64], y[64];
} Req_A3C0;
extern int D_003A6350;
int iSignalSema(int);
void func_0011A318(Req_A3C0 *p)
{
    int i;

    p = (Req_A3C0 *)((unsigned)p | 0x20000000);
    if (p->n) {
        unsigned char *dest = p->a, *uncached = (unsigned char *)((unsigned)dest | 0x20000000);
        for (i = 0; i < p->n; i++) {
            unsigned char c = p->x[i];
            *dest++ = c;
            *uncached++ = c;
        }
    }
    if (p->m) {
        unsigned char *dest = p->b, *uncached = (unsigned char *)((unsigned)dest | 0x20000000);
        for (i = 0; i < p->m; i++) {
            unsigned char c = p->y[i];
            *dest++ = c;
            *uncached++ = c;
        }
    }
    iSignalSema(D_003A6350);
}
