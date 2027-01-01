#include "common.h"

s32 func_00168B08(s32, void *);

s32 func_00168F10(s32 arg0)
{
    s32 stack[12];
    func_00168B08(arg0, stack);
    return stack[0] != 0;
}
