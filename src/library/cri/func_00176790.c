#include "common.h"

s32 func_00176790(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s16 temp;

    if ((s64)arg0 * arg3 <= (s64)arg2 * arg1) {
        temp = 1;
    } else {
        temp = 0;
    }
    return temp != 0;
}
