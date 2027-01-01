/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libm.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* __ieee754_sqrtf: from https://github.com/TheRealestNwah/sotc-decomp (src/xff/KERNEL/__ieee754_sqrtf.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;
float func_0011D690(float x)
{
    float z;
    unsigned int r, hx;
    int ix, s, q, m, t, i;
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = (x);
        (ix) = gf_u.word;
    } while (0);
    hx = ix & 0x7fffffff;
    if (!1) {
        return x * x + x;
    }
    if (((hx) < 0x00800000L)) {
        return x;
    } else if (ix < 0) {
        return (x - x) / (x - x);
    }
    m = (ix >> 23);
    if (0) {
        for (i = 0; (ix & 0x00800000L) == 0; i++) {
            ix <<= 1;
        }
        m -= i - 1;
    }
    m -= 127;
    ix = (ix & 0x007fffffL) | 0x00800000L;
    if (m & 1) {
        ix += ix;
    }
    m >>= 1;
    ix += ix;
    q = s = 0;
    r = 0x01000000L;
    while (r != 0) {
        t = s + r;
        if (t <= ix) {
            s = t + r;
            ix -= t;
            q += r;
        }
        ix += ix;
        r >>= 1;
    }
    if (ix != 0) {
        z = (1.0f) - (1.0e-30f);
        if (z >= (1.0f)) {
            z = (1.0f) + (1.0e-30f);
            if (z > (1.0f)) {
                q += 2;
            } else {
                q += (q & 1);
            }
        }
    }
    ix = (q >> 1) + 0x3f000000L;
    ix += (m << 23);
    do {
        ieee_float_shape_type sf_u;
        sf_u.word = (ix);
        (z) = sf_u.value;
    } while (0);
    return z;
}
