#include "common.h"

extern const u8 D_00415C90[];

#define LEADING_ZERO_TABLE D_00415C90
#include "long_division.h"

s64 __divdi3(s64 arg0, s64 arg1)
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
        negative = ~negative;
        right.whole = negate_long(right.whole);
    }
    result = divide_long(left.whole, right.whole, 0);
    if (negative) {
        result = negate_long(result);
    }
    return result;
}
