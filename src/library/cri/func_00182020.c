#include "common.h"

const u8 *func_0017F308(const u8 *, s32, s32);
s32 func_00182908();
s32 func_0017F170(const u8 *);

s32 func_00182020(const u8 *arg0, s32 arg1)
{
    const u8 *data = func_0017F308(arg0, arg1, 0x40);

    if (data == NULL)
        return 0;
    if (func_00182908() != 0)
        return 1;
    data += 4;
    arg1 -= data - arg0;
    if (arg1 <= 0)
        return 0;
    data = func_0017F308(data, arg1, -1);
    if (data == NULL)
        return 0;
    if (func_0017F170(data) & 0x10)
        return 0;
    return 1;
}
