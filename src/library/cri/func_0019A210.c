#include "common.h"

s32 func_00199630(s32, s32, s32, s32, s32);
s32 func_0019A570(s32, s32, s32, s32, s32, s32, s32, s32);
void func_00199720(void *, s32);

s32 func_0019A210(s32 arg0, s32 arg1, s32 arg2)
{
    s32 stack[4];
    s32 temp_v0;

    func_00199630(arg0, stack, &stack[1], &stack[2], &stack[3]);
    temp_v0 = func_0019A570((stack[0] & 0x0FFFFFFF) | 0x20000000, stack[1],
                            (stack[2] & 0x0FFFFFFF) | 0x20000000, stack[3], arg1, arg2, 0, 0);
    func_00199720(arg0, temp_v0);
    return temp_v0;
}
