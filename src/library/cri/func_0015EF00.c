#include "common.h"

s32 sprintf_00127DD8(s8 *, s8 *, ...);
s32 func_00156598(s32, s32);

extern s8 D_00418DF0;

void func_0015EF00(s32 arg0, s32 arg1, s32 arg2)
{
    s32 stack[8];
    sprintf_00127DD8(stack, &D_00418DF0, arg0, (u32)(arg1 + 0x7FF) >> 0xB);
    func_00156598(stack, arg2);
}
