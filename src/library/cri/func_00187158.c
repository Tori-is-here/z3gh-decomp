#include "common.h"

s32 func_001871C8(u32, s32, s32);
s32 func_00187198(s32, s32, s32);

extern s32 D_003DE8A4;

void func_00187158(u32 arg0, s32 arg1, s32 arg2)
{
    {
        s32 result;
        if (D_003DE8A4 == 0) {
            func_001871C8(arg0, arg1, arg2);
            result = 0;
        } else {
            func_00187198(arg0, arg1, arg2);
            result = 0;
        }
        return;
    }
}
