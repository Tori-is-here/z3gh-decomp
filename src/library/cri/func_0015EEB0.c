#include "common.h"

s32 sprintf_00127DD8(s8 *, s8 *, ...);
void func_00157D10(u8 *, s32);

extern s8 D_00418DF0;

void func_0015EEB0(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 stack[8];
    sprintf_00127DD8(stack, &D_00418DF0, arg1, (u32)(arg2 + 0x7FF) >> 0xB);
    func_00157D10(arg0, stack);
}
