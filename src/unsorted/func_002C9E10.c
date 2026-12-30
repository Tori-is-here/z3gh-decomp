#include "m2c_prelude.h"

void func_00134600(s32, s32);
void func_001F3600(s32, s32);
void func_001F3620(s32, s32);
s8 func_00282AF0(s32);
void func_002831D0(s32);
void func_002C89D0(void *);
void func_00310620(u8 *, u8);
void advance_render_animation_node(s32, float);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 D_00578830[];
extern void func_002C9D60();

typedef struct {
  s32 z;
  s32 a;
  s32 b;
  u8 pad[0xA0 - 0xC];
  s32 h;
  u8 pad2[0xC0 - 0xA4];
  u8 ab;
  u8 ac;
} S;

typedef struct { u8 p[0x1C]; void *f; } T;
static inline void setctx(s32 a)
{
  D_004282F8 = a;
  D_00428300 = 0x2000;
  D_004282FC = 0;
  set_resource_translation_context(a, 0x2000);
  g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_002C9E10(u8 *arg0)
{
  S *s;
  s32 t;
  void *v;
  s = *((S **) (arg0 + 0x30));
  setctx(s->a);
  setctx(s->a);
  t = s->b;
  if (t != 0)
  {
    advance_render_animation_node(t, 1.0f);
    collect_render_queue_records(t);
  }
  func_002C89D0(s);
  flush_render_queue_records();
  func_00134600(0, 0);
  if (func_00282AF0(s->h) < 8)
  {
    return;
  }
  {
    func_002831D0(s->h);
    s->h = 0;
    D_00578830[0] = s->ac;
    func_00310620(D_00578830, s->ab);
    func_001F3620(0x11, 0xFF);
    func_001F3600(0xA, 0);
    v = func_002C9D60;
    if (func_002C9D60 == 0) {
      v = 0;
    } else {
      v = func_002C9D60;
    }
    ((T *) arg0)->f = v;
  }
}
