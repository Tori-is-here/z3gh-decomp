#include "common.h"

s32 func_00153C40(u8 *arg0, s32 arg1, s16 *arg2, s8 *arg3, s8 *arg4, s8 *arg5, s8 *arg6, s32 *arg7, s32 *arg8,
                  s32 *arg9)
{
    if (arg1 < 16)
        return -1;
    if ((arg0[1] | arg0[0] << 8) != 0x8000)
        return -2;
    *arg2 = (arg0[2] << 8 | arg0[3]) + 4;
    *arg3 = arg0[4];
    *arg5 = arg0[5];
    *arg4 = arg0[6];
    *arg6 = arg0[7];
    *arg7 = (arg0[8] << 24 | arg0[9] << 16 | arg0[10] << 8 | arg0[11]);
    *arg8 = (arg0[12] << 24 | arg0[13] << 16 | arg0[14] << 8 | arg0[15]);
    if (*arg4 == 0)
        *arg9 = 0;
    else
        *arg9 = (*arg5 * 8 - 16) / *arg4;
    return 0;
}
