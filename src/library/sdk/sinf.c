/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libm_0011ECE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sinf: from https://github.com/TheRealestNwah/sotc-decomp (src/xff/KERNEL/sinf.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;
extern float func_0011E118(float x, float y, int iy);
extern float func_0011D760(float x, float y);
extern int __ieee754_rem_pio2f(float x, float *y);
float sinf(float x)
{
    float y[2], z = 0.0f;
    int n, ix;
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = (x);
        (ix) = gf_u.word;
    } while (0);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        return func_0011E118(x, z, 0);
    } else {
        n = __ieee754_rem_pio2f(x, y);
        switch (n & 3) {
        case 0:
            return func_0011E118(y[0], y[1], 1);
        case 1:
            return func_0011D760(y[0], y[1]);
        case 2:
            return -func_0011E118(y[0], y[1], 1);
        default:
            return -func_0011D760(y[0], y[1]);
        }
    }
}
