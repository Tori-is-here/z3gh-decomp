#include "common.h"

s32 sprintf_00127DD8(s8 *, s8 *, ...);
void func_0018A638(void *, s32);
void *memset(void *, s32, u32);

extern s8 D_0041E6B0;

void func_0018AB28(void *arg0, s32 arg1, s32 arg2)
{
    s32 stack[8];
    sprintf_00127DD8(stack, &D_0041E6B0, arg1, (u32)(arg2 + 0x7FF) >> 0xB);
    func_0018A638(arg0, stack);
    memset(stack, 0, 0x14);
}
