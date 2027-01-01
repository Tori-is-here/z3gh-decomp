/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libm_0011ECE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* floorf: from https://github.com/TheRealestNwah/sotc-decomp (src/xff/KERNEL/floorf.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;
float floorf_0011F280(float x)
{
    int i0, j0;
    unsigned int i, ix;
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = (x);
        (i0) = gf_u.word;
    } while (0);
    ix = (i0 & 0x7fffffff);
    j0 = (ix >> 23) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            if ((1.0e30f) + x > (float)0.0) {
                if (i0 >= 0) {
                    i0 = 0;
                } else if (!(ix < 0x00800000)) {
                    i0 = 0xbf800000;
                }
            }
        } else {
            i = (0x007fffff) >> j0;
            if ((i0 & i) == 0) {
                return x;
            }
            if ((1.0e30f) + x > (float)0.0) {
                if (i0 < 0) {
                    i0 += (0x00800000) >> j0;
                }
                i0 &= (~i);
            }
        }
    } else {
        return x;
    }
    do {
        ieee_float_shape_type sf_u;
        sf_u.word = (i0);
        (x) = sf_u.value;
    } while (0);
    return x;
}
