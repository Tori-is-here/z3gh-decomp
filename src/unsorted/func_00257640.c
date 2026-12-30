#include "m2c_prelude.h"

u8 * func_0024B2F0();
M2C_UNK memset_00125858();
s32 strncmp_001287D8();
extern M2C_UNK D_00422460[];
extern s32 D_00427A64;

void func_00257640(void)
{
    s32 var_s2;
    u8 *temp_s1;
    int var_s0;
    u8 *temp_v0;
    memset_00125858(D_00427A64, 0, 0x90);
    var_s2 = 0;
    var_s0 = var_s2;
    do {
        *((s32 *)(D_00427A64 + var_s0 + 0x20)) = 0;
        temp_v0 = func_0024B2F0(var_s2, -1);
        temp_s1 = *((u8 **)(temp_v0 + *((s32 *)(temp_v0 + 8)) * 4 + 0x20));
        if (strncmp_001287D8(temp_s1, D_00422460, 4) == 0) {
            *((s32 *)(D_00427A64 + var_s0 + 0x20)) = (int)(temp_s1 + *((s32 *)(temp_s1 + 0xC)));
            *((s32 *)(D_00427A64 + var_s0 + 40)) = *((s32 *)(temp_s1 + 8));
        }
        var_s2 += 1;
        var_s0 += 4;
    } while (var_s2 < 2);
}
