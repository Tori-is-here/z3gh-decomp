#include "common.h"

void func_001768F0(void);
void func_0017C878(s32, s32);
s32 func_0017C8D0(s32 *);
s32 func_00176C48(s32, s32);

extern s32 D_00439490;

void func_0017C7C8(s32 *arg0, s32 arg1, void (*arg2)())
{
    s32 *var_a0;
    void (*var_s1)();

    var_s1 = arg2;
    if (!((arg1 != 8) || (var_s1 != 0))) {
        var_s1 = func_001768F0;
    }
    if (arg0 == 0) {
        func_0017C878(arg1, var_s1);
        var_a0 = &D_00439490;
    } else {
        if (func_0017C8D0(arg0) != 0) {
            func_00176C48(0, -0xFCFDFE);
            return;
        }
        var_a0 = (u8 *)arg0 + 0x18;
    }
    var_a0[arg1] = var_s1;
}
