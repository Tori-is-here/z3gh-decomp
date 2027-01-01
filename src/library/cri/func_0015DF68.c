#include "common.h"

s32 func_0015DDC8(s32, s32, s32, s32);
s32 func_0015DE98(s32, s32, s32, s32);

void func_0015DF68(s32 arg0, s32 arg1)
{
    {
        s32 result;
        if (arg1 < 0x100) {
            func_0015DDC8(0, 0, 0, arg0);
            result = 1;
        } else {
            func_0015DE98(0, 0, 0, arg0);
            result = 1;
        }
        return;
    }
}
