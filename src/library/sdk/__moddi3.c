#include "common.h"

extern const u8 D_00415D90[];

#define LEADING_ZERO_TABLE D_00415D90
#include "long_division.h"

s64 __moddi3(s64 arg0, s64 arg1)
{
    s32 negative = 0;
    Long left;
    Long right;
    s64 result;

    left.whole = arg0;
    right.whole = arg1;
    if (left.part.high < 0) {
        negative = ~negative;
        left.whole = negate_long(left.whole);
    }
    if (right.part.high < 0) {
        right.whole = negate_long(right.whole);
    }
    divide_long(left.whole, right.whole, (u64 *)&result);
    if (negative) {
        result = negate_long(result);
    }
    return result;
}
