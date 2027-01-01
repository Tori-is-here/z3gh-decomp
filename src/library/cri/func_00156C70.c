#include "common.h"

void ADXERR_CallErrFunc1(s32);
s32 func_00156AE0(void *, s32, s32);

extern s32 D_00417F48;

s32 func_00156C70(void *arg0, s32 arg1, s32 arg2)
{
    if (arg2 & 0x3F) {
        ADXERR_CallErrFunc1((s32)&D_00417F48);
        return -3;
    }
    return func_00156AE0(arg0, arg1, arg2);
}
