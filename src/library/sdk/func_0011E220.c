/* __kernel_tanf of fdlibm, as used in newlib; Copyright (C) 1993 by Sun Microsystems, Inc.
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

extern const f32 D_00415B38[13];

f32 func_0011E220(f32 x, f32 y, s32 iy)
{
    f32 z;
    f32 r;
    f32 v;
    f32 w;
    f32 s;
    s32 ix;
    s32 hx;

    GET(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix < 0x31800000) {
        if ((s32)x == 0) {
            if ((ix | (iy + 1)) == 0)
                return 1.0f / func_0011F258(x);
            else
                return iy == 1 ? x : -1.0f / x;
        }
    }
    if (ix >= 0x3F2CA140) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = 7.8539812565e-01f - x;
        w = 3.7748947079e-08f - y;
        x = z + w;
        y = 0.0f;
    }
    z = x * x;
    w = z * z;
    r = D_00415B38[1] +
        w * (D_00415B38[3] +
             w * (D_00415B38[5] + w * (D_00415B38[7] + w * (D_00415B38[9] + w * D_00415B38[11]))));
    v = z * (D_00415B38[2] +
             w * (D_00415B38[4] +
                  w * (D_00415B38[6] + w * (D_00415B38[8] + w * (D_00415B38[10] + w * D_00415B38[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += D_00415B38[0] * s;
    w = x + r;
    if (ix >= 0x3F2CA140) {
        v = (f32)iy;
        return (f32)(1 - ((hx >> 30) & 2)) * (v - 2.0f * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1) {
        return w;
    } else {
        f32 a;
        f32 t;
        s32 i;
        z = w;
        GET(i, z);
        SET(z, i & 0xFFFFF000);
        v = r - (z - x);
        t = a = -1.0f / w;
        GET(i, t);
        SET(t, i & 0xFFFFF000);
        s = 1.0f + t * z;
        return t + a * (s + t * v);
    }
}
