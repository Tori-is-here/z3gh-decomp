#include "common.h"

typedef struct Number {
    u32 kind;
    u32 sign;
    s32 exponent;
    u64 fraction;
} Number;

typedef union Double {
    f64 value;
    struct {
        u64 fraction : 52;
        u32 exponent : 11;
        u32 sign : 1;
    } bits;
    u64 whole;
} Double;

static __inline__ s32 is_nan(const Number *x) { return x->kind == 0 || x->kind == 1; }
static __inline__ s32 is_infinity(const Number *x) { return x->kind == 4; }
static __inline__ s32 is_zero(const Number *x) { return x->kind == 2; }

f64 func_00121498(const Number *arg0)
{
    Double result;
    u64 fraction = arg0->fraction;
    s32 sign = arg0->sign;
    s32 exponent = 0;

    if (is_nan(arg0)) {
        exponent = 0x7FF;
        fraction |= 0x8000000000000;
    } else if (is_infinity(arg0)) {
        exponent = 0x7FF;
        fraction = 0;
    } else if (is_zero(arg0)) {
        exponent = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exponent = 0;
    } else {
        if (arg0->exponent < -1022) {
            exponent = 0;
            fraction = 0;
        } else if (arg0->exponent > 1023) {
            exponent = 0x7FF;
            fraction = 0;
        } else {
            exponent = arg0->exponent + 1023;
            fraction >>= 8;
        }
    }
    result.bits.fraction = fraction;
    result.bits.exponent = exponent;
    result.bits.sign = sign;
    return result.value;
}
