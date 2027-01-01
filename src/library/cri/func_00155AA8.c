#include "common.h"

void ADXERR_CallErrFunc1(s8 *);

extern s8 D_00417B58;
extern s8 D_00417B90;

s32 func_00155AA8(u32 arg0, s32 arg1)
{
    s32 var_v0;
    s8 *var_a0;

    if (arg0 >= 0x100) {
        var_a0 = &D_00417B58;
        ADXERR_CallErrFunc1(var_a0);
        var_v0 = -3;
        return var_v0;
    }
    var_v0 = 0;
    if (arg1 != 0) {
        return var_v0;
    }
    var_a0 = &D_00417B90;
    ADXERR_CallErrFunc1(var_a0);
    var_v0 = -3;
    return var_v0;
}
