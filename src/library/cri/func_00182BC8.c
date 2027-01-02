#include "common.h"

static inline s32 limit(s32 sign) { return sign < 0 ? 0x80000000 : 0x7FFFFFFF; }

/* arg0 * arg1 / arg2 with a 64-bit product; a division by zero gives the largest number of that sign. */
s32 func_00182BC8(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg2 == 0) {
        return limit(arg0 ^ arg1);
    }
    return (s64)arg0 * arg1 / arg2;
}
