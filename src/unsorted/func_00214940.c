#include "m2c_prelude.h"
#include "vu_inline.h"

void func_0020C300(void);
void func_0020C410(const void *);
void copy_vu_matrix_stack_top_or_load(const void *);
struct OrderedResourceRecord;
void dispatch_descriptor_record_phase_callbacks(struct OrderedResourceRecord *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void set_descriptor_context_pointer(void *);
void set_resource_translation_context(u8 *, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 * g_render_data_base;

void func_00214940(u8 *arg0)
{
    u128 sp30;
    u8 *temp_a0;
    u8 *temp_s0;
    temp_s0 = arg0 + 0x20;
    if (*((s32 *)(arg0 + 0x10)) != 0) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        temp_a0 = *((u8 **)(temp_s0 + 0x20));
        if (temp_a0 != 0) {
            set_resource_translation_context(temp_a0, *((s32 *)(temp_s0 + 0x28)));
        }
        temp_a0 = *((u8 **)(temp_s0 + 0x24));
        if (temp_a0 != 0) {
            set_descriptor_context_pointer(temp_a0);
        }
        push_vu_register_state(0);
        vu_load_transform(g_render_data_base + 0x60);
        vu_subtract(&sp30, *((u8 **)(g_render_data_base + 0x264)), temp_s0);
        func_0020C410(&sp30);
        copy_vu_matrix_stack_top_or_load(0);
        vu_translate(temp_s0);
        dispatch_descriptor_record_phase_callbacks(*((struct OrderedResourceRecord **)(arg0 + 0x10)));
        func_0020C300();
        pop_vu_register_states(1);
    }
}
