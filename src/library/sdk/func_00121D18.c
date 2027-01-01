#include "common.h"

typedef struct Number {
    u32 kind;
    u32 sign;
    s32 exponent;
    u64 fraction;
} Number;

static __inline__ s32 is_nan(Number *number) { return number->kind == 0 || number->kind == 1; }
static __inline__ s32 is_infinite(Number *number) { return number->kind == 4; }
static __inline__ s32 is_zero(Number *number) { return number->kind == 2; }

s32 func_00121D18(Number *a, Number *b)
{
    if (is_nan(a) || is_nan(b))
        return 1;
    if (is_infinite(a) && is_infinite(b))
        return b->sign - a->sign;
    if (is_infinite(a))
        return a->sign ? -1 : 1;
    if (is_infinite(b))
        return b->sign ? 1 : -1;
    if (is_zero(a) && is_zero(b))
        return 0;
    if (is_zero(a))
        return b->sign ? 1 : -1;
    if (is_zero(b))
        return a->sign ? -1 : 1;
    if (a->sign != b->sign)
        return a->sign ? -1 : 1;
    if (a->exponent > b->exponent)
        return a->sign ? -1 : 1;
    if (a->exponent < b->exponent)
        return a->sign ? 1 : -1;
    if (a->fraction > b->fraction)
        return a->sign ? -1 : 1;
    if (a->fraction < b->fraction)
        return a->sign ? 1 : -1;
    return 0;
}
