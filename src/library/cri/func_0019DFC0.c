#include "common.h"

s32 func_001A0890(void *, s32);

s32 func_0019DFC0(void *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 6 && arg2 == 1) {
        if (func_001A0890(arg0, 3) == 0)
            return 0;
    }
    if (arg1 == 5 && arg2 == 1) {
        if (func_001A0890(arg0, 2) == 0)
            return 0;
    }
    return 1;
}
