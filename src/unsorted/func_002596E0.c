#include "m2c_prelude.h"

typedef struct PanelState PanelState;
void func_00258E20(PanelState *);
M2C_UNK retire_tcb_record();
void set_render_record_value(s32 arg0, s32 arg1, f32 arg2);
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_animation_node();
extern void *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *g_render_data_base;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_00428304;

void func_002596E0(void *arg0)
{
    s32 temp_a0;
    s32 var_v1;
    s8 *new_var2;
    void *temp_s2;
    void *temp_s1;
    s8 *new_var;
    void *new_var3;
    new_var3 = D_00427A04;
    temp_s2 = ((u8 *)arg0) + 0x30;
    temp_s1 = ((u8 *)(*((s32 *)(((s8 *)arg0) + 0x30)))) + 0x30;
    if (g_render_data_base != 0) {
        var_v1 = *((s32 *)(((s8 *)g_render_data_base) + 0x892C));
    } else {
        var_v1 = 0;
    }
    new_var = temp_s2;
    if (var_v1 != 0) {
        return;
    }
    *((f32 *)(new_var + 8)) = *((f32 *)(new_var + 8)) + D_00428304;
    temp_a0 = *((s32 *)(((s8 *)new_var3) + 0x10EC));
    D_004282F8 = temp_a0;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x04000000, new_var3);
    g_mode_render_context_reset_word_00427EB8 = 0;
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_render_record_value(*((s32 *)(((s8 *)temp_s1) + 4)), 1, *((f32 *)(new_var + 8)));
    func_00258E20(temp_s2);
    update_render_animation_node(*((s32 *)((new_var2 = temp_s1) + 4)));
    if (*((f32 *)(new_var + 8)) > 10.0f) {
        retire_tcb_record(arg0);
    }
}
