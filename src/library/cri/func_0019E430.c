#include "common.h"

void func_0019E430(s32 arg0, s32 arg1, s32 *arg2)
{
    s32 *temp_v0;

    temp_v0 = (*(s32 **)((u8 *)((arg1 * 0x44) + arg0) + 0x1BE8));
    if (temp_v0 == 0) {
        *arg2 = 0;
        return;
    }
    *arg2 = *temp_v0;
}
