#include "common.h"

s32 func_00163F58(const char *);

s32 func_0015E9B0(const char *arg0, s32 *arg1)
{
    s32 size = func_00163F58(arg0);
    s32 count = size / 0x800;

    *arg1 = count;
    if (size - count * 0x800 > 0)
        *arg1 = count + 1;
    return 1;
}
