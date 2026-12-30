#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern u8 *g_render_data_base;
extern f32 D_004960D0[100];

void func_001EA6C0(void)
{
    u8 *temp_s3;
    s32 var_s1;
    s8 *new_var;
    s32 var_s0;
    u8 *var_s2;
    var_s1 = 0;
    var_s2 = g_render_data_base + 0x290;
    var_s0 = 0;
    *((s32 *)(((s8 *)g_render_data_base) + 0x5C0)) = 0x12000000;
    new_var = (s8 *)var_s2;
    do {
        *((f32 *)(new_var + 0x3C)) = D_004960D0[0];
        *((s32 *)(new_var + 0x40)) = 0;
        temp_s3 = g_render_data_base + var_s0 + 0x290;
        memset_00125858(temp_s3 + 0x44, 0, 0x80);
        var_s1 += 1;
        *((s32 *)(((s8 *)temp_s3) + 0xC4)) = 0;
        *((s32 *)(((s8 *)temp_s3) + 0xC8)) = 0;
        new_var += 0xCC;
        var_s1++;
        var_s1--;
        var_s0 += 0xCC;
    } while (var_s1 < 4);
}
