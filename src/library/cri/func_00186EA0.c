#include "common.h"

s32 sprintf_00127DD8(s8 *, s8 *, ...);
void *memset(void *, s32, u32);

extern s8 D_0041D718;

void func_00186EA0(void **arg0, s32 arg1, s32 arg2)
{
    s32 stack[8];
    sprintf_00127DD8(stack, &D_0041D718, arg1, (u32)(arg2 + 0x7FF) >> 0xB);
    (*(s32(**)(void **, s8 *))((u8 *)*arg0 + 0x18))(arg0, stack);
    memset(stack, 0, 0x14);
}
