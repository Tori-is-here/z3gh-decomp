#include "m2c_prelude.h"

M2C_UNK initialize_identity_matrix();
M2C_UNK memset_00125858();
extern M2C_UNK D_0053FB50[];

void func_0020FD40(s32 arg0)
{
    s32 var_s1;
    s8 *temp_s0;
    if (arg0 == -1) {
        temp_s0 = (s8 *)D_0053FB50;
        var_s1 = 0;
        do {
            memset_00125858(temp_s0, 0, 0xC0);
            initialize_identity_matrix(temp_s0 + 0x50);
            var_s1 += 1;
            *((s32 *)(temp_s0 + 0x40)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x44)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x48)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x4C)) = 0x3F800000;
            *((s32 *)(temp_s0 + 0x90)) = 0x3F800000;
            temp_s0 += 0xC0;
        } while (var_s1 < 8);
    } else {
        temp_s0 = ((s8 *)D_0053FB50) + (arg0 * 3 << 6);
        memset_00125858(temp_s0, 0, 0xC0);
        initialize_identity_matrix(temp_s0 + 0x50);
        *((s32 *)(temp_s0 + 0x40)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x44)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x48)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x4C)) = 0x3F800000;
        *((s32 *)(temp_s0 + 0x90)) = 0x3F800000;
    }
}
