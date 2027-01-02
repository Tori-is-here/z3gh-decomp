#include "common.h"

typedef union Long {
    s64 whole;
    struct {
        s32 low;
        s32 high;
    } part;
    struct {
        u32 low;
        u32 high;
    } upart;
} Long;

#define MULTIPLY(high, low, a, b) __asm__("multu %2,%3" : "=l"(low), "=h"(high) : "d"(a), "d"(b))

/* The full 64-bit product of two 32-bit numbers. */
static inline s64 wide(u32 a, u32 b)
{
    Long result;

    MULTIPLY(result.upart.high, result.upart.low, a, b);
    return result.whole;
}

s64 __muldi3(s64 arg0, s64 arg1)
{
    Long a;
    Long b;
    Long result;

    a.whole = arg0;
    b.whole = arg1;
    result.whole = wide(a.part.low, b.part.low);
    result.part.high += a.part.low * b.part.high + a.part.high * b.part.low;
    return result.whole;
}
