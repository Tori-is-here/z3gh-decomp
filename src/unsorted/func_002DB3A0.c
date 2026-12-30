#include "m2c_prelude.h"

extern u8 *D_00428504;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;
extern void set_render_runtime_word_00231E00(s32);
extern void push_render_state_record(const void *);
extern void apply_render_position_vector(void *);
extern void set_resource_translation_context(u8 *, s32);
extern void set_render_record_value(void *, s32, f32);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void pop_render_state_record(void);
extern void flush_render_queue_records(void);
void func_002DB3A0(void)
{
    u8 *state = D_00428504;
    u8 *resource;
    *(s32 *)(state + 0x48) = 0;
    if (*(s32 *)(state + 0x1C) >= 0 && *(void **)(state + 0x2C) != 0) {
        set_render_runtime_word_00231E00(0);
        push_render_state_record(0);
        apply_render_position_vector(state + 0x40);
        resource = *(u8 **)(state + 4);
        D_004282F8 = resource;
        D_004282FC = 0;
        D_00428300 = 0;
        set_resource_translation_context(resource, 0);
        D_00427EB8 = 0;
        set_render_record_value(*(void **)(state + 0x2C), 1, (f32)*(s32 *)(state + 0x1C) - 1.0f);
        advance_render_animation_node(*(void **)(state + 0x2C), 1.0f);
        collect_render_queue_records(*(void **)(state + 0x2C));
        pop_render_state_record();
        flush_render_queue_records();
    }
}
