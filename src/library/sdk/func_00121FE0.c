#include "common.h"

typedef struct Number {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s64 unknown_10;
} Number;

f64 func_00121498(Number *);

f64 func_00121FE0(s32 arg0, s32 arg1, s32 arg2, s64 arg3)
{
    Number number;

    number.unknown_00 = arg0;
    number.unknown_04 = arg1;
    number.unknown_08 = arg2;
    number.unknown_10 = arg3;
    return func_00121498(&number);
}
