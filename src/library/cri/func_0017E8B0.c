#include "common.h"

u8 *func_0017E910(u8 *, s32, s32);

s32 func_0017E8B0(u8 *arg0, s32 arg1)
{
    u8 *data = func_0017E910(arg0, arg1, 0xBA);

    if (data == NULL)
        return 0;
    data += 4;
    arg1 -= data - arg0;
    if (arg1 <= 0)
        return 0;
    return (data[0] >> 6) == 0;
}
