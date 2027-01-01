#include "common.h"

void func_00182730(void);
void func_00182800(s32, s32);
s32 func_001828E0(void *);
s32 func_00180030(s32, s32);
void func_00182998(void *, s32, s32);

extern s32 D_004394F0;

s32 func_00182738(void *arg0, s32 arg1, void (*arg2)())
{
    s32 *var_v1;
    void (*var_s0)();

    var_s0 = arg2;
    if (!((arg1 != 8) || (var_s0 != 0))) {
        var_s0 = func_00182730;
    }
    if (arg0 == 0) {
        func_00182800(arg1, var_s0);
        var_v1 = &D_004394F0;
    } else {
        if (func_001828E0(arg0) != 0) {
            return func_00180030(0, -0xFCFDFE);
        }
        var_v1 = arg0 + 0x190;
    }
    *(s32 *)((arg1 * 4) + (u8 *)var_v1) = var_s0;
    func_00182998(arg0, arg1, var_s0);
    return 0;
}
