#include "common.h"

const u8 *func_0017F308(const u8 *, s32, s32);
s32 func_0017F170(const u8 *);

s32 func_0017C348(const u8 *arg0, s32 arg1)
{
    const u8 *temp = func_0017F308(arg0, arg1, 0x40);

    if (!temp)
        return 0;
    temp += 4;
    arg1 -= temp - arg0;
    if (arg1 < 1)
        return 0;
    arg0 = temp;
    temp = func_0017F308(temp, arg1, -1);
    if (!temp)
        return 0;
    if (!(func_0017F170(temp) & 0x10))
        return 0;
    temp += 4;
    arg1 -= temp - arg0;
    if (arg1 < 1)
        return 0;
    return (*temp >> 4) == 1;
}
