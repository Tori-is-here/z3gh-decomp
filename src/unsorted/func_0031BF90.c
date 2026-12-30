#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00134600();
s32 acquire_render_record_node(s32, f32);
M2C_UNK advance_render_animation_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_0042858C;
extern void func_0031BB60(u8 *);

void func_0031BF90(u8 *arg0)
{
    f32 temp_f1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s8 *new_var;
    s32 temp_a0_5;
    u8 *temp_s0;
    u8 *temp_s2;
    u8 *temp_s2_2;
    temp_s0 = *((u8 **)(arg0 + 0x30));
    temp_s2 = g_mode_reset_word_0042858C;
    flush_render_queue_records();
    func_00134600(0, 0);
    temp_a0 = *((s32 *)(temp_s2 + 0xC));
    D_004282F8 = temp_a0;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    new_var = (s8 *)temp_s0;
    set_resource_translation_context(temp_a0, 0x6000);
    D_00427EB8 = 0;
    temp_a0_2 = *((s32 *)new_var);
    if (((void *)temp_a0_2) != 0) {
        advance_render_animation_node(temp_a0_2, 1.0f);
        collect_render_queue_records(*((s32 *)new_var));
    }
    temp_a0_3 = *((s32 *)(new_var + 4));
    if (((void *)temp_a0_3) != 0) {
        advance_render_animation_node(temp_a0_3, 1.0f);
        collect_render_queue_records(*((s32 *)(new_var + 4)));
    }
    temp_f1 = *((f32 *)(new_var + 0x14)) - D_0042803C;
    *((f32 *)(new_var + 0x14)) = temp_f1;
    if (temp_f1 <= 0.0f) {
        temp_s2_2 = g_mode_reset_word_0042858C;
        temp_a0_4 = *((s32 *)(temp_s2_2 + 0xC));
        D_004282F8 = temp_a0_4;
        D_00428300 = 0x6000;
        D_004282FC = 0;
        set_resource_translation_context(temp_a0_4, 0x6000);
        D_00427EB8 = 0;
        temp_a0_5 = *((s32 *)(new_var + 4));
        if (temp_a0_5 != 0) {
            collect_render_node_graph(temp_a0_5, 1);
        }
        *((s32 *)(temp_s0 + 4)) = acquire_render_record_node(
            *((s32 *)(*((s32 *)(*((u8 **)(temp_s2_2 + 8)) + 0x1C)) + (*((u8 *)(temp_s0 + 0x10)) + 0xE) * 4)),
            0.0f);
        *(temp_s0 + 0xF) = 3;
        set_task_callback(arg0, func_0031BB60);
    }
}
