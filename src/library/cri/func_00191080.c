#include "common.h"

s32 func_00191138(s32);
s32 func_00191190(s32, s32);
s32 func_001911E8(void *, s32, s32);

s32 func_00191080(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4)
{
    *arg4 = 0;
    if (arg1 != 2)
        return 0;
    arg2 -= 6;
    arg3 += 6;
    if (func_00191138(arg2) == 0) {
        arg2 -= 2;
        arg3 += 2;
        if (func_00191138(arg2) == 0)
            return 0;
    }
    arg2 -= 12;
    arg3 += 12;
    if (func_00191190(arg2, arg3) == 0)
        return 0;
    *arg4 = func_001911E8(arg0, arg2, arg3);
    return 1;
}
