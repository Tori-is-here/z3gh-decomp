/* __ieee754_atan2f of fdlibm, as used in newlib; Copyright (C) 1993 by Sun Microsystems, Inc.
 * Permission to use, copy, modify, and distribute is granted with this notice (LICENSES/newlib-NOTICES.txt). */
#include "common.h"

typedef union Word {
    f32 value;
    s32 bits;
} Word;

#define GET(i, d)                                                                                            \
    do {                                                                                                     \
        Word word;                                                                                           \
        word.value = (d);                                                                                    \
        (i) = word.bits;                                                                                     \
    } while (0)
#define SET(d, i)                                                                                            \
    do {                                                                                                     \
        Word word;                                                                                           \
        word.bits = (i);                                                                                     \
        (d) = word.value;                                                                                    \
    } while (0)

f32 func_0011F258(f32);
f32 atanf(f32);

f32 func_0011C558(f32 y, f32 x)
{
    f32 z;
    s32 k;
    s32 m;
    s32 hx;
    s32 hy;
    s32 ix;
    s32 iy;

    GET(hx, x);
    ix = hx & 0x7FFFFFFF;
    GET(hy, y);
    iy = hy & 0x7FFFFFFF;
    if (hx == 0x3F800000)
        return atanf(y);
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);
    if (iy < 0x800000) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return 3.1415925026e+00f + 1.0e-30f;
        case 3:
            return -3.1415925026e+00f - 1.0e-30f;
        }
    }
    if (ix < 0x800000)
        return hy < 0 ? -1.5707963e+00f - 1.0e-30f : 1.5707963e+00f + 1.0e-30f;
    k = (iy - ix) >> 23;
    if (k > 60)
        z = 1.5707963e+00f + 0.5f * 1.5099580252808664e-07f;
    else if (hx < 0 && k < -60)
        z = 0.0f;
    else
        z = atanf(func_0011F258(y / x));
    switch (m) {
    case 0:
        return z;
    case 1: {
        u32 zh;
        GET(zh, z);
        SET(z, zh ^ 0x80000000);
    }
        return z;
    case 2:
        return 3.1415925026e+00f - (z - 1.5099580252808664e-07f);
    default:
        return (z - 1.5099580252808664e-07f) - 3.1415925026e+00f;
    }
}
