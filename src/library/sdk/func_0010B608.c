#include "common.h"

s32 Deci2Call(s32, s32 *);

s32 func_0010B608(s32 arg0, s32 arg1, s32 arg2)
{
    s32 arguments[8];

    arguments[0] = arg0 & 0xFF;
    arguments[1] = arg1;
    arguments[2] = arg2;
    return Deci2Call(0x20, arguments);
}
