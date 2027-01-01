#include "common.h"

typedef struct Number {
    u32 kind;
    u32 sign;
    s32 exponent;
    u64 fraction;
} Number;

f64 func_00121498(Number *);

f64 litodp(s32 arg0)
{
    Number in;

    in.kind = 3;
    in.sign = arg0 < 0;
    if (!arg0) {
        in.kind = 2;
    } else {
        in.exponent = 60;
        if (in.sign) {
            if (arg0 == (s32)0x80000000)
                return -2147483648.0;
            in.fraction = -arg0;
        } else {
            in.fraction = arg0;
        }
        while (in.fraction < ((u64)1 << 60)) {
            in.fraction <<= 1;
            in.exponent -= 1;
        }
    }
    return func_00121498(&in);
}
