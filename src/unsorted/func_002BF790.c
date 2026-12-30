#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK set_resource_translation_context(s32, s32);
extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern u8 *g_mode_reset_word_004284D8;
void func_002BF790(u8 *arg0)
{
    u8 *temp_s3;
    s32 temp_a0;
    int var_s2;
    s32 var_s1;
    u8 *var_s0;
    temp_s3 = g_mode_reset_word_004284D8;
    temp_a0 = *((s32 *) (temp_s3 + 0x10));
    D_004282F8 = temp_a0;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    D_00427EB8 = 0;
    *((s32 *) arg0) = acquire_render_record_node(*((s32 *) (*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C)))), 0.0f);
    *((s32 *) (arg0 + 4)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + 12)), 0.0f);
    *((s32 *) (arg0 + 8)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + 24)), 0.0f);
    *((s32 *) (arg0 + 12)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + 160)), 0.0f);
    var_s2 = 0;
    var_s1 = 0;
    var_s0 = arg0;
    do
    {
        *((s32 *) (var_s0 + 0x10)) = acquire_render_record_node(*((s32 *) (((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + var_s1) + 0x4C)), 0.0f);
        var_s2 += 1;
        var_s1 += 4;
        var_s0 += 4;
    }
    while (var_s2 < 2);
    *((s32 *) (arg0 + 64)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + 36)), 0.0f);
    *((s32 *) (arg0 + 68)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + 48)), 0.0f);
    *((s32 *) (arg0 + 72)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x14))) + 4)), 0.0f);
    *((s32 *) (arg0 + 76)) = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x14))) + 28)), 0.0f);
    *((s32 *) (arg0 + 80)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + 148)), 0.0f);
    *((s32 *) (arg0 + 0x58)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s3 + 0xC))) + 0x1C))) + 0x100)), 0.0f);
    *((f32 *) (arg0 + 0x5C)) = 6.0f;
}
