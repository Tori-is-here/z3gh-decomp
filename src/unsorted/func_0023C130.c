#include "m2c_prelude.h"
typedef struct State {
    f32 time;
    f32 limit;
    s32 pad;
    s32 index;
    u8 *node;
} State;
s32 func_00230260(u8 *);
void advance_render_animation_node(u8 *, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void retire_tcb_record(s32);
void set_resource_translation_context(s32, s32);
extern s16 D_00421FB2[];
extern void (*D_00422120[])(State *);
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 *g_render_data_base;
extern s32 D_004282F8, D_004282FC, D_00428300;
extern f32 D_00428304;
extern s32 D_00428320;
extern u8 D_00541C20[];
extern s32 D_00541C80[], D_00541C84[];
void func_0023C130(u8 *arg0) {
    State *s;
    u8 *base;
    void (*cb)(State *);
    s32 a, b;
    s32 index;
    s32 *slot;
    u8 *p;
    base = D_00427A04;
    s = (State *)(arg0 + 0x30);
    if (*(s32 *)(g_render_data_base + 0x892C) != 0) return;
    cb = D_00422120[s->index];
    if (cb) { cb(s); return; }
    if (s->limit == -1.0f) return;
    s->time += D_00428304;
    if (s->node) {
        a = 0;
        b = 0;
        switch (D_00421FB2[s->index * 6]) {
        case 0: a = *(s32 *)(base + 0x115C); b = 0x04030000; break;
        case 1: a = *(s32 *)(base + 0x1110); b = 0x04010000; break;
        }
        D_004282F8 = a;
        D_00428300 = b;
        D_004282FC = 0;
        set_resource_translation_context(a,b);
        g_mode_render_context_reset_word_00427EB8 = 0;
        push_render_state_record(0);
        load_default_render_state_record(0);
        advance_render_animation_node(s->node, 1.0f);
        pop_render_state_record();
        if (s->index == 0x16 && *D_00541C80) {
            p = *(u8 **)(s->node + 0x30);
            *(f32 *)(p + 0x24) += 28.0f;
        }
        if (s->index == 0x17 && *D_00541C84) {
            p = *(u8 **)(s->node + 0x30);
            *(f32 *)(p + 0x24) += 28.0f;
        }
        if (func_00230260(s->node) == 0xFF && (index = s->index, D_00428320)) {
            slot = (s32 *)(D_00541C20 + index * 4);
            if (*slot) { retire_tcb_record(*slot); *slot = 0; }
        }
    } else {
        if (!(s->time < s->limit) && (index = s->index, D_00428320)) {
            slot = (s32 *)(D_00541C20 + index * 4);
            if (*slot) { retire_tcb_record(*slot); *slot = 0; }
        }
    }
}
