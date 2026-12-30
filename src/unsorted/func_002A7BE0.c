#include "m2c_prelude.h"

extern void *D_0042847C;

void func_002A7BE0(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v1;

    temp_v1 = (u8 *)M2C_FIELD(D_0042847C, s32 *, 0x54) + (arg0 * 8);
    M2C_FIELD(temp_v1, s32 *, 0) = arg1;
    M2C_FIELD(temp_v1, s32 *, 4) = arg2;
}
