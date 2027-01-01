/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned char pad[0x3C];
    float zmin;
    float zmax;
} SfxZHn;
int func_001A5558(void);
void func_001A5078(SfxZHn *zhn, unsigned int *src, short *dst)
{
    float zmin;
    float zmax;
    double dmin;
    double dmax;
    double inv;
    double a;
    double b;
    unsigned int v;
    short *d;
    int i;

    zmin = zhn->zmin;
    zmax = zhn->zmax;
    if (func_001A5558() == 1) {
        for (i = 0; i < 256; i++) {
            dst[i] = src[i] >> 15;
        }
        return;
    }
    d = dst;
    dmin = zmin;
    dmax = zmax;
    inv = 1.0 / (dmax - dmin);
    a = dmax * 65535.0 * inv;
    b = inv * 65535.0 * dmin * dmax;
    for (i = 0; i < 256; i++) {
        if (*src == 0)
            *src = 1;
        v = *src;
        *d = (unsigned int)(a - b / (dmax * v / 2147483647.0));
        src++;
        d++;
    }
}
