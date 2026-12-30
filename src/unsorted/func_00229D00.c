#include "m2c_prelude.h"

u8 * func_0021EC40();
u8 * func_0021EC70();

void func_00229D00(u8 *arg0) {
    u8 *temp_s0;
    u8 *temp_v0;

    temp_s0 = func_0021EC40(M2C_FIELD(arg0, s32 *, 0));
    temp_v0 = func_0021EC70(M2C_FIELD(arg0, s32 *, 0));
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        M2C_FIELD(temp_s0, s32 *, 0x20) = (s32) M2C_FIELD(temp_v0, s32 *, 0x10);
        M2C_FIELD(temp_s0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_s0, s32 *, 0) = (s32) (M2C_FIELD(temp_s0, s32 *, 0) | 0x100000);
        return;
    }
    M2C_FIELD(temp_s0, s32 *, 0) = (s32) (M2C_FIELD(temp_s0, s32 *, 0) & 0xFFEFFFFF);
}
