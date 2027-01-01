#include "common.h"

const u8 *func_0017F308(const u8 *, s32, s32);
s32 func_0017F170(const u8 *);

s32 func_00181CE8(const u8 **arg0, s32 *arg1, s32 *arg2)
{
    s32 size;
    s32 result;
    const u8 *data = func_0017F308(*arg0, *arg1, -1);

    if (data == NULL) {
        result = 0;
        size = *arg1;
    } else {
        result = func_0017F170(data);
        size = data - *arg0;
    }
    *arg1 -= size;
    *arg0 += size;
    *arg2 += size;
    return result;
}
