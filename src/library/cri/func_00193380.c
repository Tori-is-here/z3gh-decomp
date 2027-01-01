#include "common.h"

s32 func_0018FF48(s32);
s32 func_0018FF68(s32);

s32 func_00193380(s32 arg0, s32 arg1)
{
    if (arg1 != 0x80000)
        return 0;
    if (func_0018FF48(arg0) != 0 || func_0018FF68(arg0) != 0)
        return 0;
    return 1;
}
