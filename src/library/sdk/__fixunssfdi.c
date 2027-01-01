#include "common.h"

u64 __fixunssfdi(f32 arg0)
{
    f64 value = arg0;
    u64 whole;

    if (value < 0)
        return 0;
    whole = (u32)(value * (1.0 / 4294967296.0));
    whole <<= 32;
    value -= (f64)whole;
    if (value < 0)
        whole -= (u32)(-value);
    else
        whole += (u32)value;
    return whole;
}
