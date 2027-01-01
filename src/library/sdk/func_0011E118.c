#include "common.h"

typedef union Bits {
    f32 value;
    s32 word;
} Bits;

f32 func_0011E118(f32 x, f32 y, s32 tail)
{
    f32 z;
    f32 r;
    f32 v;
    s32 high;

    do {
        Bits bits;
        bits.value = x;
        high = bits.word;
    } while (0);
    high &= 0x7FFFFFFF;
    if (high < 0x32000000) {
        if ((s32)x == 0)
            return x;
    }
    z = x * x;
    v = z * x;
    r = 8.3333337680e-03f +
        z * (-1.9841270114e-04f + z * (2.7557314297e-06f + z * (-2.5050759689e-08f + z * 1.5896910177e-10f)));
    if (tail == 0)
        return x + v * (-1.6666667163e-01f + z * r);
    return x - ((z * (0.5f * y - v * r) - y) - v * -1.6666667163e-01f);
}
