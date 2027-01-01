#include "common.h"

s32 func_0019E0E8(void *, s32);
s32 func_001A0848(void *, s32);
s32 func_001A0878(void *, s32);

s32 func_0019B1B8(void *arg0)
{
    s32 first;
    s32 second;

    if (func_0019E0E8(arg0, 5) == 0)
        first = 1;
    else {
        first = func_001A0848(arg0, 6);
        first |= func_001A0878(arg0, 6);
    }
    if (func_0019E0E8(arg0, 6) == 0)
        second = 1;
    else {
        second = func_001A0848(arg0, 7);
        second |= func_001A0878(arg0, 7);
    }
    if (first != 0 && second != 0)
        return 1;
    return 0;
}
