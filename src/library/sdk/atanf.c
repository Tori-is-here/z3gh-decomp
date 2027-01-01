/* atanf of fdlibm, as used in newlib; Copyright (C) 1993 by Sun Microsystems, Inc.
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

extern const f32 D_00415C38[4];
extern const f32 D_00415C48[4];
extern const f32 D_00415C58[11];

f32 atanf(f32 x)
{
    f32 w;
    f32 s1;
    f32 s2;
    f32 z;
    s32 ix;
    s32 hx;
    s32 id;

    GET(hx, x);
    ix = hx & 0x7FFFFFFF;
    if (ix >= 0x50800000) {
        if (hx > 0)
            return D_00415C38[3] + D_00415C48[3];
        else
            return -D_00415C38[3] - D_00415C48[3];
    }
    if (ix < 0x3EE00000) {
        if (ix < 0x31000000) {
            if (1.0e30f + x > 1.0f)
                return x;
        }
        id = -1;
    } else {
        x = func_0011F258(x);
        if (ix < 0x3F980000) {
            if (ix < 0x3F300000) {
                id = 0;
                x = (2.0f * x - 1.0f) / (2.0f + x);
            } else {
                id = 1;
                x = (x - 1.0f) / (x + 1.0f);
            }
        } else {
            if (ix < 0x401C0000) {
                id = 2;
                x = (x - 1.5f) / (1.0f + 1.5f * x);
            } else {
                id = 3;
                x = -1.0f / x;
            }
        }
    }
    z = x * x;
    w = z * z;
    s1 = z * (D_00415C58[0] +
              w * (D_00415C58[2] +
                   w * (D_00415C58[4] + w * (D_00415C58[6] + w * (D_00415C58[8] + w * D_00415C58[10])))));
    s2 = w * (D_00415C58[1] +
              w * (D_00415C58[3] + w * (D_00415C58[5] + w * (D_00415C58[7] + w * D_00415C58[9]))));
    if (id < 0) {
        return x - x * (s1 + s2);
    } else {
        z = D_00415C38[id] - ((x * (s1 + s2) - D_00415C48[id]) - x);
        return hx < 0 ? -z : z;
    }
}
