#include "common.h"

s32 ftoi(double arg0)
{
    u64 value = *(u64 *)&arg0;
    s64 exponent;

    exponent = (value << 1) >> 53;
    exponent -= 1075;
    if (exponent < -53)
        return 0;
    if (exponent >= 13)
        return 9999;
    value = (value << 12) >> 12;
    value |= 1LL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        value >>= (exponent - 2);
        if ((value & 3) == 3)
            value = (value >> 2) + 1;
        else
            value >>= 2;
    } else
        value <<= exponent;
    return value;
}
