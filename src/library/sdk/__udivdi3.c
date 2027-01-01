#include "common.h"

extern const u8 D_00415E90[];

#define LEADING_ZERO_TABLE D_00415E90
#include "long_division.h"

u64 __udivdi3(u64 arg0, u64 arg1)
{
    return divide_long(arg0, arg1, 0);
}
