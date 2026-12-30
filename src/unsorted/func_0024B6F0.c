#include "m2c_prelude.h"

extern s32 D_00427A5C;

void func_0024B6F0(void *arg0, s32 arg1) {
    M2C_FIELD((D_00427A5C + (M2C_FIELD(arg0, s32 *, 0x1350) * 0x480)), s32 *, 0x24) = arg1;
}
