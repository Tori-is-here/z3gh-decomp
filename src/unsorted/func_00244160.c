#include "m2c_prelude.h"

M2C_UNK func_00258B60();
M2C_UNK release_file_work_reference();
extern u8 *D_00427A04;
extern u8 *g_render_data_base;
extern M2C_UNK D_00541CC0[];

void func_00244160(void)
{
    s32 var_s0;
    s8 *var_s2;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *var_s1;
    var_s0 = 0;
    var_s1 = D_00427A04;
    if (0 < *((s32 *)(g_render_data_base + 0x8918))) {
        var_s2 = D_00541CC0;
        do {
            temp_a0 = (u8 *)(*((s32 *)(var_s2 + 0x10)));
            if (temp_a0 != 0) {
                release_file_work_reference(temp_a0);
            }
            *((s32 *)(var_s2 + 0x10)) = 0;
            *((s32 *)(var_s1 + 0x1118)) = 0;
            temp_a0_2 = (u8 *)(*((s32 *)(var_s1 + 0x114C)));
            if (temp_a0_2 != 0) {
                func_00258B60(temp_a0_2);
            }
            var_s0 += 1;
            var_s2 += 4;
            var_s1 += 4;
        } while (var_s0 < *((s32 *)(g_render_data_base + 0x8918)));
        var_s2++;
        var_s2--;
    }
}
