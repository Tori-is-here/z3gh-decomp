#include "common.h"

u64 __fixunsdfdi(f64 arg0)
{
    u64 whole;

    if (arg0 < 0)
        return 0;
    whole = (u32)(arg0 * (1.0 / 4294967296.0));
    whole <<= 32;
    arg0 -= (f64)whole;
    if (arg0 < 0)
        whole -= (u32)(-arg0);
    else
        whole += (u32)arg0;
    return whole;
}
