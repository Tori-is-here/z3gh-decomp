#include "common.h"

s32 func_00153B18(const u8 *arg0, s32 arg1, s16 *arg2)
{
    s32 i;
    s32 found = 0x7FFFFFFF;
    s32 mark = 0x80;

    for (i = 0; i < arg1 - 1; i += 2)
        if (*(const s16 *)(arg0 + i) == mark) {
            if (i < found)
                found = i;
            break;
        }
    if (found != 0x7FFFFFFF) {
        *arg2 = found;
        return 0;
    }
    *arg2 = 0;
    return -1;
}
