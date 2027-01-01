#include "common.h"

f64 func_0011E9A8(f64);

s32 func_00182C38(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg2 == 0)
        return (arg0 ^ arg1) >= 0 ? 0x7FFFFFFF : (-2147483647 - 1);
    return func_0011E9A8((f64)arg0 * arg1 / arg2 + 0.5);
}
