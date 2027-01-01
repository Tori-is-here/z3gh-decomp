/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libm.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef union {
    float value;
    unsigned int word;
} fshape_CAB8;
extern const float D_0041568C;
float func_0011C738(float);
float func_0011CA18(float x)
{
    float y, z;
    int i, k, hx;

    do {
        fshape_CAB8 gf_u;
        gf_u.value = (x);
        (hx) = gf_u.word;
    } while (0);
    k = 0;
    if ((hx & 0x7fffffff) < 0x00800000)
        return D_0041568C; /* -two25/zero, folded by the compiler */
    if (hx < 0)
        return (x - x) / 0.0f;
    k += (hx >> 23) - 127;
    i = ((unsigned int)k & 0x80000000) >> 31;
    hx = (hx & 0x007fffff) | ((0x7f - i) << 23);
    y = (float)(k + i);
    do {
        fshape_CAB8 sf_u;
        sf_u.word = (hx);
        (x) = sf_u.value;
    } while (0);
    z = y * 7.9034151668e-07f + 4.3429449201e-01f * func_0011C738(x);
    return z + y * 3.0102920532e-01f;
}
