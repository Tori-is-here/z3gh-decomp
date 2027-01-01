#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
} Object;

void ADXERR_CallErrFunc1(s8 *);
s32 func_00156938(void *, s32, s32);

extern s8 D_00417E18;
extern s8 D_00417E40;
extern s8 D_00417E70;

s32 ADXF_ReadSj32(Object *arg0, s32 arg1, s32 arg2)
{
    s32 var_v0;
    s8 *var_a0;

    if (arg0 == 0) {
        var_a0 = &D_00417E18;
        ADXERR_CallErrFunc1(var_a0);
        return -3;
    }
    if (arg1 < 0) {
        var_a0 = &D_00417E40;
        ADXERR_CallErrFunc1(var_a0);
        return -3;
    }
    if (arg2 == 0) {
        var_a0 = &D_00417E70;
        ADXERR_CallErrFunc1(var_a0);
        return -3;
    }
    var_v0 = 0;
    if (arg0->unknown_01 == 2) {
        return var_v0;
    }
    var_v0 = func_00156938(arg0, arg1, arg2);
    arg0->unknown_02 = 1;
    return var_v0;
}
