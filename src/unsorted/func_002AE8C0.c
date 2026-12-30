#include "m2c_prelude.h"
#include "task_callback.h"

void func_00134600(s32, s32);
f32 func_002B7BA0(void);
void advance_render_animation_node(s32, f32);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void query_render_animation_mask(s32, f32);
void set_render_runtime_word_00231E00(s32);
void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428480;
extern s16 D_004960B4[];
extern void func_002AE6C0();

void func_002AE8C0(void *arg0)
{
    s32 temp_a0;
    s32 temp_s2;
    u8 *s0;
    s0 = D_00428480;
    func_00134600(0, 0);
    set_render_runtime_word_00231E00(D_004960B4[0]);
    temp_a0 = *((s32 *)(s0 + 0x78));
    D_004282F8 = temp_a0;
    D_00428300 = 0x890100;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x890100);
    g_mode_render_context_reset_word_00427EB8 = 0;
    temp_s2 = *((s32 *)(s0 + 0x80));
    push_render_state_record(0);
    push_render_state_record(0);
    advance_render_animation_node(temp_s2, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(temp_s2);
    pop_render_state_record();
    flush_render_queue_records();
    *((f32 *)(s0 + 0x98)) += func_002B7BA0();
    query_render_animation_mask((*((s32 **)(*((u8 **)(s0 + 0x74)) + 0x1C)))[*((s32 *)(s0 + 0x90))],
                                *((f32 *)(s0 + 0x98)));
    if (*((f32 *)(s0 + 0x98)) < 30.0f) {
        return;
    }
    *((f32 *)(s0 + 0x98)) = 0.0f;
    *((TaskCallback *)(((u8 *)arg0) + 0x1C)) = checked_callback(func_002AE6C0);
}
