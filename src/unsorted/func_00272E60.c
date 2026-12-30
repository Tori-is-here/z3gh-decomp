#include "m2c_prelude.h"

s32 func_002BC250(s32);
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void queue_zbuf_register_update(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428394;
extern void func_00272B40(u8 *);

typedef struct { u8 pad[0x1C]; void (*fn)(u8 *); } Obj;
typedef struct { s32 idx; s32 pad; s32 cnt; } Sub;

void func_00272E60(u8 *arg0)
{
  s32 a;
  u8 *p;
  Sub *s;
  a = *((s32 *) (D_00428394 + 0x1C));
  D_004282F8 = a;
  D_00428300 = 0x11401100;
  D_004282FC = 0;
  set_resource_translation_context(a, 0x11401100);
  g_mode_render_context_reset_word_00427EB8 = 0;
  queue_zbuf_register_update(0, 1);
  push_render_state_record(0);
  load_default_render_state_record(0);
  p = D_00428394;
  s = (Sub *) (p + 0x28);
  build_and_dispatch_render_records_from_source_graph(*((s32 *) ((*((s32 *) ((*((u8 **) (p + 0x18))) + 0x14))) + (s->idx * 4))), 1, ((f32) (*((s32 *) (p + 0x30)))) * D_0042803C);
  s->cnt++;
  pop_render_state_record();
  queue_zbuf_register_update(0, 0);
  if (func_002BC250(0) != 4)
  {
    return;
  }
  {
    void (*f)(u8 *) = func_00272B40;
    ((Obj *)arg0)->fn = f == 0 ? 0 : f;
  }
}
