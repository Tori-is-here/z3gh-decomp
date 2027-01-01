#include "common.h"

u8 *func_0017E910(u8 *arg0, s32 arg1, u8 arg2)
{
    s32 i;

    for (i = 0; i + 3 < arg1; i++, arg0++)
        if (arg0[0] == 0 && arg0[1] == 0 && arg0[2] == 1 && arg0[3] == arg2)
            return arg0;
    return NULL;
}
