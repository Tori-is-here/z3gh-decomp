#include "common.h"

extern const u8 D_00415F90[];

#define LEADING_ZERO_TABLE D_00415F90
#include "long_division.h"

u64 __umoddi3(u64 arg0, u64 arg1)
{
    u64 remainder;

    divide_long(arg0, arg1, &remainder);
    return remainder;
}
