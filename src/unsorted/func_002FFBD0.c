#include "m2c_prelude.h"

void func_00134600(s32, s32);
void advance_render_animation_node(void *, f32);
void append_render_queue_record(s32);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_00428550;

typedef struct {
  void *node;
  s32 recs[47];
  f32 timer;
  s16 state;
  u16 ids[36];
} S;

void func_002FFBD0(void *arg0)
{
    S *s = *((S **)(((u8 *)arg0) + 0x30));
    void *g = D_00428550;
    void *node;
    s32 i;
    s32 a;
    f32 t;
    func_00134600(0, 0);
    a = *((s32 *)(((u8 *)g) + 0xC));
    D_004282F8 = a;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x6000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    a = *((s32 *)(((u8 *)D_00428550) + 0xC));
    D_004282F8 = a;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x6000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    node = s->node;
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
    if (s->state == 2) {
        for (i = 0; i < 0x24; i++) {
            if (s->ids[i] != 0xFFFF)
                append_render_queue_record(s->recs[i]);
        }
    }
    flush_render_queue_records();
    t = s->timer - D_0042803C;
    s->timer = t;
    if (t > 0.0f) {
        return;
    }
    s->state = 4;
    *((s32 *)(((u8 *)arg0) + 0x1C)) = 0;
}
