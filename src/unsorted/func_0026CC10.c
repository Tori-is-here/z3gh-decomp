#include "m2c_prelude.h"
#include "task_callback.h"
M2C_UNK func_0026B310();
M2C_UNK func_0026B670();
M2C_UNK func_002C84A0();
void advance_render_animation_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
s32 request_audio_resource_on_route();
void set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_00428388;
extern f32 D_004960D4[];
extern void func_0026C560();
void func_0026CC10(u8 *arg0)
{
    f32 temp_f1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s3;
    u8 *temp_s0;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 var_s4;
    s32 var_s4_2;
    u8 *temp_s2;
    u8 *var_s3;
    u8 *var_s3_2;
    temp_s2 = g_mode_reset_word_00428388;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    temp_a0 = *((s32 *)(temp_s2 + 0x10));
    D_004282F8 = temp_a0;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    D_00427EB8 = 0;
    temp_s3 = *((s32 *)temp_s0);
    if (((void *)temp_s3) != 0) {
        advance_render_animation_node(temp_s3, 1.0f);
        collect_render_queue_records(temp_s3);
    }
    var_s4 = 0;
    var_s3 = temp_s0;
    do {
        temp_s5 = *((s32 *)(var_s3 + 0x2C));
        if (((void *)temp_s5) != 0) {
            advance_render_animation_node(temp_s5, 1.0f);
            collect_render_queue_records(temp_s5);
        }
        var_s4 += 1;
        var_s3 += 4;
    } while (var_s4 < 2);
    func_0026B670(temp_s0);
    func_0026B310(temp_s0);
    var_s4_2 = 0;
    var_s3_2 = temp_s0;
    do {
        temp_s5_2 = *((s32 *)(var_s3_2 + 4));
        if (((void *)temp_s5_2) != 0) {
            advance_render_animation_node(temp_s5_2, 1.0f);
            collect_render_queue_records(temp_s5_2);
        }
        var_s4_2 += 1;
        var_s3_2 += 4;
    } while (var_s4_2 < 2);
    flush_render_queue_records();
    temp_f1 = *((f32 *)(temp_s0 + 0x5C)) - D_0042803C;
    *((f32 *)(temp_s0 + 0x5C)) = temp_f1;
    if (temp_f1 <= 0.0f) {
        func_002C84A0(*((s32 *)(temp_s0 + 0x58)), 0);
        *((s32 *)(temp_s0 + 0x50)) = 0;
        *((s32 *)(temp_s0 + 0x4C)) = 0;
        *((s32 *)(temp_s0 + 0x60)) = request_audio_resource_on_route(1, 0x211BF, 0);
        set_audio_route_gain(*((s32 *)(temp_s0 + 0x60)), D_004960D4[0]);
        set_audio_route_state(*((s32 *)(temp_s0 + 0x60)), 1);
        *(temp_s0 + 0x54) = 0;
        *((f32 *)(temp_s0 + 0x48)) = 5.0f;
        *(temp_s0 + 0x64) = 0;
        temp_a0_2 = *((s32 *)(temp_s2 + 0x10));
        D_004282F8 = temp_a0_2;
        D_00428300 = 0x1000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0_2, 0x1000);
        D_00427EB8 = 0;
        *((s32 *)(temp_s0 + 0x3C)) = build_render_node_from_source(
            *((s32 *)(*((u8 **)(*((u8 **)(temp_s2 + 0xC)) + 0x14)) + 0x10)), 0.0f);
        set_task_callback(arg0, func_0026C560);
    }
}
