#include "m2c_prelude.h"
#include "vu_inline.h"

extern void func_0020C300(void);
extern void func_0020C3C0(s32);
extern void configure_view_projection_state(void *, float, float);
extern void dispatch_descriptor_record_phase_callbacks(s32);
extern void fill_default_view_projection_parameters(void *);
extern void pop_vu_register_states(s32);
extern void push_vu_register_state(void *);
extern void set_resource_translation_context(s32, s32);
extern void transform_four_vectors_with_two_global_matrices(s32);
extern u8 g_mode_vu_render_state_context_003A7000[128];
extern void *D_00427D24;
extern s32 g_mode_render_context_reset_word_00427EB8;

void func_002C5EF0(void)
{
    float vector[4];
    u8 sp10[0x60];
    s32 temp_a0;
    s32 temp_a0_2;
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    fill_default_view_projection_parameters(sp10);
    configure_view_projection_state(sp10, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    vector[0] = -8.0f;
    vector[1] = 1.0f;
    vector[2] = -24.0f;
    vector[3] = 1.0f;
    vu_translate(vector);
    func_0020C3C0(0);
    g_mode_render_context_reset_word_00427EB8 = 0;
    temp_a0 = *((s32 *)(((u8 *)D_00427D24) + 0xD0));
    if (temp_a0 != 0) {
        set_resource_translation_context(temp_a0, *((s32 *)(((u8 *)D_00427D24) + 0xD8)));
    }
    temp_a0_2 = *((s32 *)(((u8 *)D_00427D24) + 0x1B8));
    if (temp_a0_2 != 0) {
        dispatch_descriptor_record_phase_callbacks(temp_a0_2);
    }
    pop_vu_register_states(1);
    func_0020C300();
}
