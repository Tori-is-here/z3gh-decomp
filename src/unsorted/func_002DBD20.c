#include "m2c_prelude.h"

void func_00145040(s32, s32, s32, s32);
void func_00145200(s32, s32, f32);
extern f32 D_004960D0[];

void func_002DBD20(s32 arg0, s16 *arg1, s32 arg2, s32 arg3)
{
    s32 upper[2] = {0, arg2 - 1};
    s32 lower[2] = {arg2 - 1, 0};
    s32 old;
    old = *arg1;
    if (arg0 & 0x80) {
        *arg1 = old - 1;
        if (*arg1 < 0) {
            *arg1 = upper[arg3];
        }
    } else if (arg0 & 0x20) {
        *arg1 += 1;
        if (*arg1 >= arg2) {
            *arg1 = lower[arg3];
        }
    }
    if (old != *arg1) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 2, 0);
        }
    }
}
