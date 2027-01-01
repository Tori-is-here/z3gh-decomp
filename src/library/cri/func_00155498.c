#include "common.h"

extern s32 D_003B87F8;

s32 func_00155150(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 arg6, s16 arg7, s32 arg8,
                  s16 arg9, s16 arg10);
s32 func_00154D88(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 arg6, s16 arg7, s32 arg8,
                  s16 arg9, s16 arg10);
s32 func_00155498(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 arg6, s16 arg7, s32 arg8,
                  s16 arg9, s16 arg10)
{
    if (D_003B87F8 == 0)
        return func_00155150(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    return func_00154D88(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
}
