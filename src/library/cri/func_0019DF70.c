#include "common.h"

s32 func_0019DFC0(s32, s32, s32);

void func_0019DF70(s32 arg0, s32 arg1, s32 arg2)
{
    if (func_0019DFC0(arg0, arg1, arg2) != 0) {
        (*(s32 *)((u8 *)((arg1 * 4) + arg0) + 0xB30)) = arg2;
    }
}
