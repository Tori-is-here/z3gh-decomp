/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libm_0011ECE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* copysignf: from https://github.com/nathanialf/ico-pc (sce/libm/common/sf_copysign.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;
float func_0011F140(float x, float y)
{
    unsigned int ix, iy;
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = (x);
        (ix) = gf_u.word;
    } while (0);
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = (y);
        (iy) = gf_u.word;
    } while (0);
    do {
        ieee_float_shape_type sf_u;
        sf_u.word = ((ix & 0x7fffffff) | (iy & 0x80000000));
        (x) = sf_u.value;
    } while (0);
    return x;
}
