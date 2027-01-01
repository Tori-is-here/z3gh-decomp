#include "common.h"

f64 __floatdidf(s64 arg0)
{
    f64 value = (s32)(arg0 >> 32);

    value *= 65536.0;
    value *= 65536.0;
    value += (u32)(arg0 & 0xFFFFFFFF);
    return value;
}
