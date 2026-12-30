#include "m2c_prelude.h"

void func_00134600(s32, s32);
void func_002EA140(void);
s32 func_002ED7B0(void);
void advance_render_animation_node(s32, float);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_render_runtime_word_00231E00(s16);
void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428480;
extern s16 D_004960B4[];
extern void func_002AE9E0();

typedef struct { u8 pad[0x1C]; void (*fn)(); } A;
void func_002AEB20(A *arg0)
{
    u8 *s0;
    s32 s2;
    s32 a0;
    s0 = D_00428480;
    func_00134600(0, 0);
    set_render_runtime_word_00231E00(*D_004960B4);
    a0 = *((s32 *)(s0 + 0x78));
    D_004282F8 = a0;
    D_00428300 = 0x890000;
    D_004282FC = 0;
    set_resource_translation_context(a0, 0x890000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    s2 = *((s32 *)(s0 + 0x80));
    push_render_state_record(0);
    push_render_state_record(0);
    advance_render_animation_node(s2, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(s2);
    pop_render_state_record();
    flush_render_queue_records();
    switch (func_002ED7B0()) {
    case 4:
        func_002EA140();
        break;

    case 5:

    case 3:
        break;

    default:
        return;
    }

    arg0->fn = (func_002AE9E0 == 0) ? (0) : (func_002AE9E0);
    *((s32 *)(s0 + 0x98)) = 0;
}
