#include "common.h"

s32 func_001828E0(void *);
s32 func_00180030(s32, s32);

extern s32 D_004394F0;

s32 func_00182850(void *arg0, s32 arg1, s32 *arg2)
{
    s32 *var_a0;

    if (arg0 == 0) {
        var_a0 = &D_004394F0;
    } else {
        if (func_001828E0(arg0) != 0) {
            return func_00180030(0, -0xFCFDF0);
        }
        var_a0 = arg0 + 0x190;
    }
    *arg2 = *(s32 *)((arg1 * 4) + (u8 *)var_a0);
    return 0;
}
