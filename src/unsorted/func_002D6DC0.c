#include "m2c_prelude.h"

M2C_UNK func_001F6B60();
M2C_UNK func_001F6BE0();
M2C_UNK func_001F88B0();
M2C_UNK memcpy_001256A0();
M2C_UNK prepare_resource_transform_matrix();
M2C_UNK process_resource_transform_object();
M2C_UNK process_transform_matrix_descriptor();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;
extern M2C_UNK D_0044AAB8[];
extern M2C_UNK D_0044AAF8[];
extern s32 *D_004D27C0[4];

void func_002D6DC0(u8 *arg0)
{
    s32 *temp_s1_2;
    u8 *temp_s1;
    s8 *new_var;
    u8 *temp_s2;
    new_var = arg0;
    temp_s1 = (u8 *)D_004D27C0[0][7];
    temp_s1_2 = new_var + 0x30;
    temp_s2 = arg0 + 0x30;
    if (*temp_s1_2 != 0) {
        memcpy_001256A0(D_0044AAB8, temp_s2 + 0x10, 0x10);
        memcpy_001256A0(D_0044AAF8, temp_s2 + 0x20, 0x10);
    }
    if (temp_s1 != 0) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        set_resource_translation_context(temp_s1, 0x02001000);
    }
    func_001F88B0(*((u8 **)(arg0 + 0x10)));
    temp_s1_2 = *((s32 **)(*((u8 **)(new_var + 0x10)) + 8));
    func_001F6BE0(arg0);
    if (temp_s1_2 != 0) {
        prepare_resource_transform_matrix(*temp_s1_2);
        process_resource_transform_object(*temp_s1_2);
    } else {
        process_transform_matrix_descriptor(*((s32 *)(*((u8 **)(new_var + 0x10)) + 4)));
    }
    func_001F6B60(arg0);
}
