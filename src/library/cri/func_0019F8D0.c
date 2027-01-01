#include "common.h"

void func_0019F9E8(void *, s32 *, s32 *);
void func_0019F930(s32, s32, s32);
void func_0019F998(s32, s32, s32);

void func_0019F8D0(void *arg0, u32 arg1)
{
    s32 stack[4];

    if (arg1 >= 2) {
        if (arg1 == 2) {
            func_0019F9E8(arg0, stack, &stack[1]);
            func_0019F930(arg0, stack[0], stack[1]);
            func_0019F998(arg0, stack[0], stack[1]);
        }
    }
}
