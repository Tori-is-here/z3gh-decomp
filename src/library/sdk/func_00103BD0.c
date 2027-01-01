#include "common.h"

s32 func_00104728(s32, s32);
void func_001037A8(s32, s32 *, s32 *, s32, s32, s32, s32, s32);

void func_00103BD0(s32 arg0, s32 arg1[2][2][2], s32 *arg2, s32 arg3[2][2], s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 arg10)
{
    if (arg5 == 1) {
        if (arg6 == 0 && arg9 == 0)
            arg3[1][arg4] = arg3[0][arg4] = func_00104728(arg0, 1);
        func_001037A8(arg0, arg1[0][arg4], arg2, arg7, arg8, arg9, arg10, 0);
        arg1[1][arg4][0] = arg1[0][arg4][0];
        arg1[1][arg4][1] = arg1[0][arg4][1];
    } else {
        arg3[0][arg4] = func_00104728(arg0, 1);
        func_001037A8(arg0, arg1[0][arg4], arg2, arg7, arg8, arg9, arg10, 0);
        arg3[1][arg4] = func_00104728(arg0, 1);
        func_001037A8(arg0, arg1[1][arg4], arg2, arg7, arg8, arg9, arg10, 0);
    }
}
