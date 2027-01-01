#include "common.h"

typedef union Bits {
    f32 value;
    s32 word;
} Bits;

f32 func_0011D760(f32 x, f32 y)
{
    f32 a;
    f32 hz;
    f32 z;
    f32 r;
    f32 qx;
    s32 high;

    do {
        Bits bits;
        bits.value = x;
        high = bits.word;
    } while (0);
    high &= 0x7FFFFFFF;
    if (high < 0x32000000) {
        if ((s32)x == 0)
            return 1.0f;
    }
    z = x * x;
    r = z * (0.0416666645f +
             z * (-1.3888889225e-03f +
                  z * (2.4801587642e-05f +
                       z * (-2.7557314297e-07f + z * (2.0875723372e-09f + z * -1.1359647598e-11f)))));
    if (high < 0x3E99999A)
        return 1.0f - (0.5f * z - (z * r - x * y));
    if (high > 0x3F480000) {
        qx = 0.28125f;
    } else {
        Bits bits;
        bits.word = high - 0x01000000;
        qx = bits.value;
    }
    hz = 0.5f * z - qx;
    a = 1.0f - qx;
    return a - (hz - (z * r - x * y));
}
