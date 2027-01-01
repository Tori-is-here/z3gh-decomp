#include "common.h"

s64 __fixunsdfdi(f64);

s64 __fixdfdi(f64 arg0)
{
    if (arg0 < 0.0)
        return -__fixunsdfdi(-arg0);
    return __fixunsdfdi(arg0);
}
