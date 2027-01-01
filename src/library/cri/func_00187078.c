#include "common.h"

s32 func_001870F0(s32, s32, u32);
s32 func_001870B8(s32, s32, s32);

extern s32 D_003DE8A4;

void func_00187078(s32 arg0, s32 arg1, u32 arg2)
{
    {
        s32 result;
        if (D_003DE8A4 == 0) {
            func_001870F0(arg0, arg1, arg2);
            result = 0;
        } else {
            func_001870B8(arg0, arg1, arg2);
            result = 0;
        }
        return;
    }
}
