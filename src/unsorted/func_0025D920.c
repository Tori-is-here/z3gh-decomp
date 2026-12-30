#include "m2c_prelude.h"

M2C_UNK func_0021EA90();
#include "preview_panel_task.h"

void advance_render_animation_node(s32 a, f32 b);
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK retire_tcb_record();
M2C_UNK set_resource_translation_context();
extern void *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *g_render_data_base;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_00428304;

void func_0025D920(void *arg0)
{
    s32 temp_a0;
    s8 *new_var3;
    s32 var_v1;
    void *temp_s0;
    void *temp_s1;
    void *temp_s3;
    temp_s0 = ((u8 *)arg0) + 0x30;
    temp_s1 = D_00427A04;
    temp_s3 = ((u8 *)(*((s32 *)(((s8 *)arg0) + 0x30)))) + 0x30;
    func_0021EA90(*((s32 *)(((s8 *)arg0) + 0x64)));
    if (g_render_data_base != 0) {
        var_v1 = *((s32 *)(((s8 *)g_render_data_base) + 0x892C));
    } else {
        var_v1 = 0;
    }
    if (var_v1 != 0) {
        return;
    }
    new_var3 = (s8 *)(((u8 *)arg0) + 0x30);
    *((f32 *)(new_var3 + 8)) = *((f32 *)(new_var3 + 8)) + D_00428304;
    temp_a0 = *((s32 *)(((s8 *)temp_s1) + 0x10EC));
    D_004282FC = 0;
    D_004282F8 = temp_a0;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x04000000);
    g_mode_render_context_reset_word_00427EB8 = (g_mode_render_context_reset_word_00427EB8 = 0);
    push_render_state_record(0);
    advance_render_animation_node(*((s32 *)(((s8 *)temp_s3) + 4)), 1.0f);
    pop_render_state_record();
    func_0025D7E0(temp_s0, 0xF6);
    if (!(*((f32 *)(((s8 *)temp_s0) + 8)) < 30.0f)) {
        retire_tcb_record(arg0);
    }
}
