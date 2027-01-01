#include "common.h"

s32 func_001143F8(s32, s32, s32);

extern s32 D_003A3738;

s32 func_00114490(s32 arg0)
{
    s32 stack[4];
    func_001143F8(stack, D_003A3738 + (arg0 * 4), 4);
    return *stack;
}
