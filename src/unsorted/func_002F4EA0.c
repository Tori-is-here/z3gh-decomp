#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, s32, f32);
void advance_render_animation_node(s32, f32);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern s8 D_00410690[];
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428538;

void func_002F4EA0(void)
{
  u8 *g;
  u8 *s0;
  u8 *v;
  u8 *n;
  u8 *v1;
  s32 s1, s3, s2, a1, a0;
  g = D_00428538;
  *(s32 *)(g + 0xC) = 0;
  s1 = *(s32 *)(g + 0xC);
  s0 = D_00428538;
  v = *(u8 **)(g + 0x18);
  s2 = *(s8 *)(v + 2);
  s3 = *(s8 *)(v + 1);
  if (*(s32 *)(s0 + 4) != 0) {
    collect_render_node_graph(*(s32 *)(s0 + 4), 1);
    *(s32 *)(s0 + 4) = 0;
  }
  a1 = s2 + s3 * 8;
  n = *(u8 **)(s0 + 0x4C);
  v1 = (u8 *)((s32 *)s0 + s2);
  if (0.75f * (f32)((s32 *)(s0 + 0x28))[s2] < (f32)*(s16 *)(n + 0x10) ||
      0.75f * (f32)((s32 *)(s0 + 0x38))[s2] < (f32)*(s16 *)(n + 0x12)) {
    a1 += 4;
  }
  *(s32 *)(s0 + 4) = acquire_render_record_node(
      *(s32 *)(*(s32 *)(*(u8 **)(s0 + 0x50) + 0x1C) + (D_00410690[a1] + s1) * 4), a1, 0.0f);
  a0 = *(s32 *)(s0 + 0x54);
  D_004282F8 = a0;
  D_00428300 = 0x05000000;
  D_004282FC = 0;
  set_resource_translation_context(a0, 0x05000000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  advance_render_animation_node(*(s32 *)(s0 + 4), 0.0f);
}
