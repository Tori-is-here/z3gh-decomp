#include "common.h"

s32 func_0017EF68(s32 *);
s32 func_0017ED98(s32, s32);

s32 func_0017CE98(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    *(s32 *)arg3 = 0;
    *(s32 *)arg4 = 0;
    if (func_0017EF68(arg0) != 0) {
        return func_0017ED98(0, -0xFDFCFF);
    }
    return (*(s32(**)(s32, s32, s32, s32, s32))(arg0 + 0xC4))(arg0, arg1, arg2, arg3, arg4);
}
