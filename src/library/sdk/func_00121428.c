#include "common.h"

typedef struct Number {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Number;

f32 func_00121310(Number *);

f32 func_00121428(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Number number;

    number.unknown_00 = arg0;
    number.unknown_04 = arg1;
    number.unknown_08 = arg2;
    number.unknown_0C = arg3;
    return func_00121310(&number);
}
