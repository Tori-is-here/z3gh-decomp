#include "common.h"

s32 func_001A0890(s32, s32);
s32 func_0019E0E8(s32, s32);

s32 func_0019D568(s32 arg0, s32 *arg1, s32 *arg2)
{
    s32 temp_v0;

    if (func_001A0890(arg0, 2) != 0) {
        temp_v0 = func_0019E0E8(arg0, 5);
        if (temp_v0 == 1) {
            *arg2 = temp_v0;
            return *arg1 == 0;
        }
    }
    *arg2 = 0;
    return 0;
}
