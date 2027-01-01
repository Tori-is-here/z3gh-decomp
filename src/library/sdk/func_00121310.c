#include "common.h"

typedef struct Number {
    u32 kind;
    s32 sign;
    s32 exponent;
    u32 fraction;
} Number;

typedef union Single {
    f32 value;
    struct {
        u32 fraction : 23;
        u32 exponent : 8;
        u32 sign : 1;
    } bits;
} Single;

static __inline__ s32 is_zero(Number *number) { return number->kind == 2; }

f32 func_00121310(Number *arg0)
{
    Single result;
    u32 fraction = arg0->fraction;
    u32 sign = arg0->sign;
    s32 exponent = 0;

    if (is_zero(arg0)) {
        fraction = 0;
    } else if (fraction != 0) {
        if (arg0->exponent < -126) {
            fraction = 0;
        } else if (arg0->exponent > 128) {
            exponent = 255;
            fraction = 0;
        } else if (arg0->exponent == 128 && (s32)fraction < 0) {
            exponent = 255;
            fraction = 0;
        } else {
            exponent = arg0->exponent + 127;
            fraction >>= 7;
        }
    }
    result.bits.fraction = fraction;
    result.bits.exponent = exponent;
    result.bits.sign = sign;
    return result.value;
}
