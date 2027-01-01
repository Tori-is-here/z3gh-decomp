#include "common.h"

s32 func_00191A60(s32 arg0, s32 arg1, s32 (*arg2)(s32, s32, s32 *))
{
    s32 value;

    if (arg2(arg0, arg1 & 0xFF, &value) == 0)
        return -1;
    return value;
}
