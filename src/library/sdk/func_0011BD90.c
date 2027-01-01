/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libm.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* __ieee754_acosf: from https://github.com/TheRealestNwah/sotc-decomp (src/xff/KERNEL/__ieee754_acosf.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;
extern float func_0011D690(float x);
float func_0011BD90(float x)
{
    float z, p, q, r, w, s, c, df;
    int hx, ix;
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = (x);
        (hx) = gf_u.word;
    } while (0);
    ix = hx & 0x7fffffff;
    if (ix == 0x3f800000) {
        if (hx > 0) {
            return 0.0f;
        } else {
            return (3.1415925026e+00f) + (float)2.0 * (7.5497894159e-08f);
        }
    } else if (ix > 0x3f800000) {
        return (x - x) / (x - x);
    }
    if (ix < 0x3f000000) {
        if (ix <= 0x23000000) {
            return (1.5707962513e+00f) + (7.5497894159e-08f);
        }
        z = x * x;
        p = z * ((1.6666667163e-01f) +
                 z * ((-3.2556581497e-01f) +
                      z * ((2.0121252537e-01f) + z * ((-4.0055535734e-02f) +
                                                      z * ((7.9153501429e-04f) + z * (3.4793309169e-05f))))));
        q = (1.0000000000e+00f) +
            z * ((-2.4033949375e+00f) +
                 z * ((2.0209457874e+00f) + z * ((-6.8828397989e-01f) + z * (7.7038154006e-02f))));
        r = p / q;
        return (1.5707962513e+00f) - (x - ((7.5497894159e-08f) - x * r));
    } else if (hx < 0) {
        z = ((1.0000000000e+00f) + x) * (float)0.5;
        p = z * ((1.6666667163e-01f) +
                 z * ((-3.2556581497e-01f) +
                      z * ((2.0121252537e-01f) + z * ((-4.0055535734e-02f) +
                                                      z * ((7.9153501429e-04f) + z * (3.4793309169e-05f))))));
        q = (1.0000000000e+00f) +
            z * ((-2.4033949375e+00f) +
                 z * ((2.0209457874e+00f) + z * ((-6.8828397989e-01f) + z * (7.7038154006e-02f))));
        s = func_0011D690(z);
        r = p / q;
        w = r * s - (7.5497894159e-08f);
        return (3.1415925026e+00f) - (float)2.0 * (s + w);
    } else {
        int idf;
        z = ((1.0000000000e+00f) - x) * (float)0.5;
        s = func_0011D690(z);
        df = s;
        do {
            ieee_float_shape_type gf_u;
            gf_u.value = (df);
            (idf) = gf_u.word;
        } while (0);
        do {
            ieee_float_shape_type sf_u;
            sf_u.word = (idf & 0xfffff000);
            (df) = sf_u.value;
        } while (0);
        c = (z - df * df) / (s + df);
        p = z * ((1.6666667163e-01f) +
                 z * ((-3.2556581497e-01f) +
                      z * ((2.0121252537e-01f) + z * ((-4.0055535734e-02f) +
                                                      z * ((7.9153501429e-04f) + z * (3.4793309169e-05f))))));
        q = (1.0000000000e+00f) +
            z * ((-2.4033949375e+00f) +
                 z * ((2.0209457874e+00f) + z * ((-6.8828397989e-01f) + z * (7.7038154006e-02f))));
        r = p / q;
        w = r * s + c;
        return (float)2.0 * (df + w);
    }
}
