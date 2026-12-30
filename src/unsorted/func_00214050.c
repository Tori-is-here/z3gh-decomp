#include "m2c_prelude.h"
#include "vu_inline.h"

void func_0020C300(void);
void func_0020C3C0(s32);
void dispatch_descriptor_record_phase_callbacks(s32);
void pop_vu_register_states(s32);
void push_vu_register_state(s32);
void set_descriptor_context_pointer(s32);
void set_resource_translation_context(s32, s32);
void transform_vectors_with_vu_matrix(void *);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 g_render_data_base;
typedef struct { u8 pad[0x40]; float m[4][4]; u8 rest[0x2140 - 0x80]; } E;
extern E D_0051E750[];

void func_00214050(u8 *arg0)
{
    u8 *s0 = arg0 + 0x20;
    E *e = &D_0051E750[*((s16 *)(arg0 + 0x66))];
    if (*((s32 *)(arg0 + 0x10)) != 0) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        if (*((s32 *)(s0 + 0x20)) != 0) {
            set_resource_translation_context(*((s32 *)(s0 + 0x20)), *((s32 *)(s0 + 0x28)));
        }
        if (*((s32 *)(s0 + 0x24)) != 0) {
            set_descriptor_context_pointer(*((s32 *)(s0 + 0x24)));
        }
        push_vu_register_state(g_render_data_base + 0x60);
        transform_vectors_with_vu_matrix(e->m);
        func_0020C3C0(0);
        vu_load_transform(e->m);
        dispatch_descriptor_record_phase_callbacks(*((s32 *)(arg0 + 0x10)));
        pop_vu_register_states(1);
        func_0020C300();
    }
}
