#include "m2c_prelude.h"

M2C_UNK func_0020D1D0();
M2C_UNK func_0024B380();
M2C_UNK initialize_identity_matrix();
M2C_UNK memset_00125858();
extern s8 D_0051E750[];

void func_00211BC0(s32 arg0)
{
    s32 var_s1;
    s8 *temp_s0;
    if (arg0 == -1) {
        var_s1 = 0;
        temp_s0 = D_0051E750;
        do {
            memset_00125858(temp_s0, 0, 0x2140);
            initialize_identity_matrix(temp_s0 + 0x40);
            var_s1 += 1;
            *((s32 *)(temp_s0 + 0x30)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x34)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x38)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x3C)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x2128)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x2130)) = 0x3F800000;
            temp_s0 += 0x2140;
        } while (var_s1 < 0x10);
        func_0020D1D0();
        func_0024B380();
    } else {
        temp_s0 = D_0051E750 + arg0 * 0x2140;
        memset_00125858(temp_s0, 0, 0x2140);
        initialize_identity_matrix(temp_s0 + 0x40);
        *((s32 *)(temp_s0 + 0x30)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x34)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x38)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x3C)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x2128)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x2130)) = 0x3F800000;
    }
}
