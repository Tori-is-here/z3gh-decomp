#include "common.h"

void func_00194018(s32, s32, s32, void *);
void func_001854E8(void *, void *);

void func_00185340(s32 arg0, s32 arg1, s32 arg2, void *arg3)
{
    s32 stack[4];
    func_00194018(arg0, arg1, arg2, stack);
    func_001854E8(stack, arg3);
}
