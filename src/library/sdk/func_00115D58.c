#include "common.h"

void func_00115D58(u64 arg0, s32 *arg1, s32 *arg2)
{
    s32 seconds = arg0 / 147456000;

    if (arg1 != NULL)
        *arg1 = seconds;
    if (arg2 != NULL)
        *arg2 = (arg0 - (u64)(u32)seconds * 147456000) * 1000000 / 147456000;
}
