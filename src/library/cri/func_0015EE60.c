#include "common.h"

s32 sprintf_00127DD8(s8 *, s8 *, ...);
void ADXT_StartFname(u8 *, s32);

extern s8 D_00418DF0;

void func_0015EE60(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 stack[8];
    sprintf_00127DD8(stack, &D_00418DF0, arg1, (u32)(arg2 + 0x7FF) >> 0xB);
    ADXT_StartFname(arg0, stack);
}
