#include "common.h"

s32 func_001682C8(s8);

s32 func_00168300(s8 arg0, s8 arg1)
{
    s32 temp_s0;

    temp_s0 = func_001682C8(arg0);
    return ((temp_s0 ^ func_001682C8(arg1)) != 0) ? -1 : 0;
}
