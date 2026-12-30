#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
extern u8 *func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
extern void *func_0020D490(s32, s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void set_descriptor_context_pointer(void *);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void func_0020C410(void *);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void dispatch_descriptor_record_phase_callbacks(void *);
extern void func_0020C300(void);
void func_0024E500(u8 *effect)
{
    f32 direction[4];
    u8 *setup = *(u8 **)(effect + 0xC);
    s32 bank = *(s32 *)(*(u8 **)(effect + 8) + 0x1350);
    u8 *resource = func_0020D630(bank, *(s16 *)(setup + 0x20), *(s16 *)(setup + 0x22));

    set_resource_translation_context(resource, func_0020D360(bank, *(s16 *)(setup + 0x20), *(s16 *)(setup + 0x22)));
    if (*(s16 *)(setup + 0x60)) {
        void *descriptor = func_0020D490(bank, *(s16 *)(setup + 0x5A), *(s16 *)(setup + 0x60));

        if (descriptor)
            set_descriptor_context_pointer(descriptor);
    }
    if (*(void **)(effect + 0x44)) {
        push_vu_register_state(0);
        vu_load_transform(g_render_data_base + 0x60);
        vu_subtract(direction, *(void **)(g_render_data_base + 0x264), effect + 0x20);
        func_0020C410(direction);
        copy_vu_matrix_stack_top_or_load(0);
        vu_translate(effect + 0x20);
        dispatch_descriptor_record_phase_callbacks(*(void **)(effect + 0x44));
        pop_vu_register_states(1);
        func_0020C300();
    }
}
