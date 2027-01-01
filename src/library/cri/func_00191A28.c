#include "common.h"

s32 func_00191A28(s32 arg0, s32 (*arg1)(s32, s32 *))
{
    s32 value;

    if (arg1(arg0, &value) == 0)
        return -1;
    return value;
}
