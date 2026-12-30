#include "m2c_prelude.h"

extern s32 D_00427A5C;

void func_0024B6C0(void *arg0, f32 fparg0) {
    M2C_FIELD((D_00427A5C + (M2C_FIELD(arg0, s32 *, 0x1350) * 0x480)), f32 *, 0x20) = fparg0;
}
