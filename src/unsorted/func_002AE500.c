#include "m2c_prelude.h"
#include "vu_inline.h"
void func_00134600(s32,s32);
void func_0029EB90(s32,s32);
void func_002A0DF0(void);
void func_002ACD90(void);
f32 func_002B7BA0(void);
void advance_render_animation_node(void *, f32);
void begin_fade_increment_with_callbacks(s32,s32,s32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(const void *);
s32 query_render_animation_mask(void *, f32);
void rebuild_input_state_from_snapshot(void *,const void *);
void set_render_runtime_word_00231E00(s32);
void set_resource_translation_context(const void *,u32);
extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern u8 *D_00428480;
extern M2C_UNK D_0046A5B0[], D_00495599[], D_0055FA40[]; extern u8 D_00496098[], D_0049C020[];
extern s32 D_0055FA50[];
extern void func_0012E450(f32);
void func_002AE500(void)
{
    f32 temp_f0;
    f32 one;
    s8 *timeline_base;
    s32 temp_a0;
    u8 *temp_s1;
    u8 *temp_s0;
    u8 *temp_s1_2;
    u8 *temp_v0;
    u8 *temp_v1;
    u8 *query_state;
    u8 *query_track;
    temp_s0 = D_00428480;
    func_00134600(0, 0);
    timeline_base = (s8 *)D_00496098;
    set_render_runtime_word_00231E00(*((s16 *)(timeline_base + 0x1C)));
    temp_a0 = *((s32 *)(temp_s0 + 0x78));
    D_004282F8 = temp_a0;
    D_00428300 = 0x890100;
    D_004282FC = 0;
    set_resource_translation_context((void *)((u32)temp_a0), 0x890100);
    D_00427EB8 = 0;
    temp_s1 = *((u8 **)(temp_s0 + 0x84));
    push_render_state_record(0);
    push_render_state_record(0);
    one = 1.0f;
    advance_render_animation_node(temp_s1, one);
    pop_render_state_record();
    collect_render_queue_records(temp_s1);
    pop_render_state_record();
    query_state = temp_s0;
    flush_render_queue_records();
    temp_f0 = func_002B7BA0();
    *((f32 *)(temp_s0 + 0x98)) += temp_f0;
    temp_f0 = *((f32 *)(temp_s0 + 0x98));
    {
        s32 track_offset = *((s32 *)(query_state + 0x94)) * 4;
        u32 table;
        query_track = *((u8 **)(temp_s0 + 0x74));
        table = *((u32 *)(query_track + 0x1C));
        query_render_animation_mask(*((void **)(table + track_offset)), temp_f0);
    }
    if (!(*((f32 *)(temp_s0 + 0x98)) < 30.0f)) {
        *((f32 *)(temp_s0 + 0x98)) = 0.0f;
        temp_s1_2 = D_00428480;
        if (*((s32 *)(temp_s1_2 + 8)) != 0) {
            func_002ACD90();
        }
        if (*((s32 *)(temp_s1_2 + 0x124)) >= 0) {
            func_002A0DF0();
        }
        if (*((s32 *)(temp_s0 + 0x7C)) != 0) {
            temp_v0 = (u8 *)D_0049C020;
            temp_v0 += *((s8 *)(((u8 *)D_0049C020) + 0x2AEF0)) * 0x1210;
            temp_v1 = temp_v0 + 0x80;
            temp_v0 = temp_v1 + 0x11C0;
            vu_copy(temp_v0, D_0055FA40);
            *((s32 *)(temp_v1 + 0x11D0)) = *D_0055FA50;
            begin_fade_increment_with_callbacks(10, 0, 0);
            func_0029EB90(3, 0);
            rebuild_input_state_from_snapshot(D_0046A5B0, D_00495599);
        }
        func_0012E450(one);
    }
}
