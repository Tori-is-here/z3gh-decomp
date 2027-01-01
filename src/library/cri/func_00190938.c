#include "common.h"

s32 func_0017E840(const u8 *);

const u8 *func_00190938(const u8 *arg0, s32 arg1, s32 arg2)
{
    for (; arg1 >= 4; arg1--, arg0++)
        if (func_0017E840(arg0) == arg2)
            return arg0;
    return NULL;
}
