#include "m2c_prelude.h"

extern void *D_0042847C;

void func_002A7140(s32 arg0, s32 arg1, void *arg2) {
    void *temp_v1;

    s32 *tab = *(s32 **)((u8 *)D_0042847C + 0x4C);

    temp_v1 = (u8 *)*(s32 *)((u8 *)tab + (arg0 * 4)) + (arg1 << 5);
    M2C_FIELD(temp_v1, f32 *, 4) = (f32) M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(temp_v1, f32 *, 0xC) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(temp_v1, f32 *, 8) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(temp_v1, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v1, s32 *, 0x14) = 0;
}
