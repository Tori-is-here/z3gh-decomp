#include "m2c_prelude.h"

void func_002EE750(void *);
s32 acquire_render_record_node(s32, f32);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern u8 D_00426D60[];
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_002EF8D0(u8 *);

void func_002EF7C0(void *arg0)
{
  s8 *s;
  f32 f;
  s32 a;
  s = *(s8 **)((s8 *)arg0 + 0x30);
  *(s32 *)(s + 0x10C) = *(s32 *)(s + 0x10C) + *(s32 *)(s + 0x114);
  *(s32 *)(s + 0x10C) = (u16)*(s32 *)(s + 0x10C);
  func_002EE750(s);
  f = *(f32 *)(s + 0x11C) - D_0042803C;
  *(f32 *)(s + 0x11C) = f;
  if (f <= 0.0f)
  {
    *(s16 *)(*(s8 **)(s + 0x128) + 0x34) = *(s16 *)(s + 0x104);
    *(s8 *)(s + 0xE3) = 0;
    a = *(s32 *)(s + 4);
    D_004282F8 = a;
    D_00428300 = 0x7000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x7000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    a = *(s32 *)(s + 0x20);
    if (a != 0)
      collect_render_node_graph(a, 0);
    *(s32 *)(s + 0x20) = acquire_render_record_node(
      (*(s32 **)(*(s8 **)(s + 0) + 0x1C))[D_00426D60[*(s16 *)(s + 0x104)]], 0.0f);
    *(s8 *)(s + 0x108) = 2;
    *(s32 *)(s + 0x10C) = *(s32 *)(s + 0x110);
    *(void (**)(u8 *))((s8 *)arg0 + 0x1C) = (func_002EF8D0 == 0) ? 0 : func_002EF8D0;
  }
}
