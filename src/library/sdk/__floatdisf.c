#include "common.h"

f32 __floatdisf(s64 arg0)
{
    f64 value;

    if (!(-((s64)1 << 53) < arg0 && arg0 < ((s64)1 << 53))) {
        if (arg0 & 0x7FF)
            arg0 |= 0x800;
    }
    value = (s32)(arg0 >> 32);
    value *= 65536.0;
    value *= 65536.0;
    value += (u32)(arg0 & 0xFFFFFFFF);
    return (f32)value;
}
