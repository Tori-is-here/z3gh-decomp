#include "common.h"

typedef struct Number {
    u32 kind;
    s32 sign;
    s32 exponent;
    u64 fraction;
} Number;

static __inline__ s32 is_zero(Number *number) { return number->kind == 2; }
static __inline__ s32 is_nan(Number *number) { return number->kind == 0 || number->kind == 1; }
static __inline__ s32 is_infinite(Number *number) { return number->kind == 4; }

void func_00121570(f64 *, Number *);

s32 dptoli(f64 arg0)
{
    Number number;
    s32 value;

    func_00121570(&arg0, &number);
    if (is_zero(&number))
        return 0;
    if (is_nan(&number))
        return 0;
    if (is_infinite(&number))
        return number.sign ? (-2147483647 - 1) : 0x7FFFFFFF;
    if (number.exponent < 0)
        return 0;
    if (number.exponent > 30)
        return number.sign ? (-2147483647 - 1) : 0x7FFFFFFF;
    value = number.fraction >> (60 - number.exponent);
    return number.sign ? -value : value;
}
