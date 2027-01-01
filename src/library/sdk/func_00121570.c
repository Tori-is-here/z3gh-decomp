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

void func_00121570(Double *arg0, Number *arg1)
{
    u64 fraction = arg0->whole & 0xFFFFFFFFFFFFF;
    s32 exponent = (s32)(arg0->whole >> 52) & 0x7FF;
    s32 sign = (s32)(arg0->whole >> 63);

    arg1->sign = sign;
    if (exponent == 0) {
        arg1->kind = 2;
    } else if (exponent == 0x7FF) {
        arg1->exponent = 1023;
        if (fraction == 0) {
            arg1->kind = 4;
            arg1->fraction = 0x1000000000000000;
        } else {
            if (fraction & 0x8000000000000)
                arg1->kind = 1;
            else
                arg1->kind = 0;
            arg1->fraction = fraction;
        }
    } else {
        arg1->exponent = exponent - 1023;
        arg1->kind = 3;
        arg1->fraction = (fraction << 8) | 0x1000000000000000;
    }
}
