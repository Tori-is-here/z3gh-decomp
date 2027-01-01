/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libm_0011ECE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* scalbnf: from https://github.com/TheRealestNwah/sotc-decomp (src/xff/KERNEL/scalbnf.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;
extern float func_0011F140(float x, float y);
float func_0011F358(float x, int n)
{
    int k, ix;
    unsigned int hx;
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = (x);
        (ix) = gf_u.word;
    } while (0);
    hx = ix & 0x7fffffff;
    k = hx >> 23;
    if (hx < 0x00800000) {
        return x;
    }
    k = k + n;
    if (k > 0xff) {
        return (1.0e+30f) * func_0011F140((1.0e+30f), x);
    }
    if (k > 0) {
        do {
            ieee_float_shape_type sf_u;
            sf_u.word = ((ix & 0x807fffff) | (k << 23));
            (x) = sf_u.value;
        } while (0);
        return x;
    }
    if (n > 50000) {
        return (1.0e+30f) * func_0011F140((1.0e+30f), x);
    } else {
        return (1.0e-30f) * func_0011F140((1.0e-30f), x);
    }
}
