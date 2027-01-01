#include "common.h"

typedef struct Number {
    u32 kind;
    u32 sign;
    s32 exponent;
    u64 fraction;
} Number;

extern Number D_00416090;

void func_00121570(f64 *, Number *);
f64 func_00121498(Number *);

static __inline__ s32 is_infinite(Number *number) { return number->kind == 4; }
static __inline__ s32 is_zero(Number *number) { return number->kind == 2; }

static __inline__ Number *divide(Number *a, Number *b)
{
    u64 bit;
    u64 numerator;
    u64 denominator;
    u64 quotient;

    if (a->kind < 2)
        return a;
    if (b->kind < 2)
        return b;
    a->sign ^= b->sign;
    if (is_infinite(a) || is_zero(a)) {
        if (a->kind == b->kind)
            return &D_00416090;
        return a;
    }
    if (is_infinite(b)) {
        a->fraction = 0;
        a->exponent = 0;
        return a;
    }
    if (is_zero(b)) {
        a->kind = 4;
        return a;
    }
    a->exponent -= b->exponent;
    numerator = a->fraction;
    denominator = b->fraction;
    if (numerator < denominator) {
        numerator *= 2;
        a->exponent--;
    }
    bit = (u64)1 << 60;
    quotient = 0;
    while (bit) {
        if (numerator >= denominator) {
            quotient |= bit;
            numerator -= denominator;
        }
        bit >>= 1;
        numerator *= 2;
    }
    a->fraction = quotient;
    return a;
}

f64 dpdiv(f64 arg0, f64 arg1)
{
    Number a;
    Number b;
    func_00121570(&arg0, &a);
    func_00121570(&arg1, &b);
    return func_00121498(divide(&a, &b));
}
