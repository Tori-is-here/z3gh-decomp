#include "common.h"

void func_00187670(void *, s32, s32, void *);
s32 sscanf(s8 *, s8 *, ...);

extern s8 D_0041D760;

void func_001876D0(void *arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    s32 stack[4];
    func_00187670(arg0, arg1, arg2, stack);
    if (stack[0] != 0) {
        sscanf(stack[0], &D_0041D760, arg3);
        return;
    }
    *arg3 = -1;
}
