#include "common.h"

s32 func_001A2250(s32, s32);
s8 *func_001A2520(s8 *, s32 *, s32 *);

s32 func_001A22E0(s32 arg0, s32 *arg1, s32 *arg2)
{
    s32 stack[12];
    s32 var_v0;

    var_v0 = func_001A2250(arg0, stack);
    if (var_v0 != 0) {
        var_v0 = func_001A2520(stack, arg1, arg2) != 0;
    }
    return var_v0;
}
