#include "m2c_prelude.h"

u8 * func_0024B2F0();
s32 strncmp_001287D8();
extern M2C_UNK D_00422460[];
extern s32 D_00427A64;

void func_00257710(s32 arg0)
{
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;
    temp_s0 = (u8 *)(arg0 * 4);
    *((s32 *)(D_00427A64 + temp_s0 + 0x20)) = 0;
    temp_v0 = func_0024B2F0();
    temp_s1 = ((u8 **)(temp_v0 + 0x20))[M2C_FIELD(temp_v0, s32 *, 8)];
    if (strncmp_001287D8(temp_s1, D_00422460, 4) == 0) {
        *((s32 *)(D_00427A64 + temp_s0 + 0x20)) = (int)(temp_s1 + M2C_FIELD(temp_s1, s32 *, 0xC));
        M2C_FIELD(temp_s0 + D_00427A64, s32 *, 40) = M2C_FIELD(temp_s1, s32 *, 8);
    }
}
