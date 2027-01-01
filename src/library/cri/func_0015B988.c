#include "common.h"

s32 func_00153C40(s32, s32, s16 *, s8 *, s8 *, s8 *, s8 *, s32, s32, s32 *);

s32 func_0015B988(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 arg4, s32 arg5)
{
    s16 first;
    s8 second;
    s8 third;
    s8 fourth;
    s8 fifth;
    s32 sixth;
    s32 result = func_00153C40(arg0, arg1, &first, &second, &third, &fourth, &fifth, arg4, arg5, &sixth);

    *arg3 = fifth;
    *arg2 = third;
    return result;
}
