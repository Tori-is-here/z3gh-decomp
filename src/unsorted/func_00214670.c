#include "m2c_prelude.h"
#include "vu_inline.h"

void func_0020C300(void);
void func_0020C410(const void *);
void copy_vu_matrix_stack_top_or_load(void *);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
float scale_normalize_xyz_copy_and_return_length(float, float *, const float *);
void set_descriptor_context_pointer(void *);
void set_resource_translation_context(u8 *, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 * g_render_data_base;

void func_00214670(u8 *arg0)
{
    u128 storage40;
    u128 storage30;
    u8 *temp_a0;
    u8 *temp_a0_2;
    s8 *new_var;
    s32 var_v0;
    u8 *temp_s0;
    temp_s0 = arg0 + 0x20;
    if (*((s32 *)((new_var = (s8 *)arg0) + 0x10)) != 0) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        temp_a0 = *((u8 **)(temp_s0 + 0x20));
        if (temp_a0 != 0) {
            set_resource_translation_context(temp_a0, *((s32 *)(temp_s0 + 0x28)));
        }
        temp_a0_2 = *((u8 **)(temp_s0 + 0x24));
        if (temp_a0_2 != 0) {
            set_descriptor_context_pointer(temp_a0_2);
        }
        push_vu_register_state(0);
        {
            u8 *vu_ptr0 = g_render_data_base + 0x60;
            vu_load_transform(vu_ptr0);
        }
        {
            u8 *vu_ptr0;
            vu_ptr0 = *((u8 **)(g_render_data_base + 0x264));
            vu_subtract(&storage30, vu_ptr0, temp_s0);
        }
        func_0020C410(&storage30);
        if (g_render_data_base != 0) {
            var_v0 = *((const s32 *)(g_render_data_base + 0x892c));
        } else {
            var_v0 = 0;
        }
        if (var_v0 == 0) {
            scale_normalize_xyz_copy_and_return_length(
                *((const float *)(temp_s0 + 0x30)), (float *)(&storage40), (const float *)(temp_s0 + 0x10));
            {
                u8 *vu_ptr0 = (u8 *)(&storage40);
                vu_add(temp_s0, temp_s0, vu_ptr0);
            }
        }
        copy_vu_matrix_stack_top_or_load(0);
        vu_translate(temp_s0);
        dispatch_descriptor_record_phase_callbacks(*((u8 **)(arg0 + 0x10)));
        pop_vu_register_states(1);
        func_0020C300();
    }
}
