#include "common.h"

u8 *func_00150D08(u8 *, s32, s32 *, s32 *, s32 *, s32 *, s32 *);

s32 func_00151078(u8 *arg0, s32 arg1, s16 *arg2, s8 *arg3, s8 *arg4, s8 *arg5, s8 *arg6, s32 *arg7, s32 *arg8,
                  s32 *arg9, s32 *arg10)
{
    s32 rate;
    s32 channels;
    s32 bits;
    s32 samples;
    u8 *end;

    if (arg1 < 8) {
        *arg2 = 0;
        return -1;
    }
    end = func_00150D08(arg0, arg1, &rate, &channels, &bits, &samples, arg10);
    if (end == NULL)
        return -1;
    *arg2 = end - arg0;
    if (*arg2 <= 0)
        return -1;
    *arg7 = rate;
    *arg6 = channels;
    *arg4 = bits;
    *arg8 = samples;
    *arg3 = -1;
    *arg5 = *arg6 * *arg4 / 8;
    *arg9 = 1;
    return 0;
}
