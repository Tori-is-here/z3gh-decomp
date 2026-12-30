#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_002F8A10(void *arg0)
{
  s8 *p = (s8 *)arg0;
  s32 temp_a0;
  temp_a0 = *(s32 *)(p + 0x244);
  D_004282F8 = temp_a0;
  D_00428300 = 0x4000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x4000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  *(s32 *)(p + 0x60) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x240) + 0x14) + 4), 0.0f);
  *(s32 *)(p + 0x64) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x240) + 0x14) + 0x10), 0.0f);
  *(s32 *)(p + 0x68) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x240) + 0x1C) + 0x24), 0.0f);
  *(s32 *)(p + 0x6C) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x240) + 0x1C) + 0x28), 0.0f);
  *(s32 *)(p + 0x70) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x240) + 0x1C) + 0x34), 0.0f);
  *(s32 *)(p + 0x74) = acquire_render_record_node(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x240) + 0x1C) + 0x38), 0.0f);
  *(s32 *)(p + 0x78) = build_render_node_from_source(*(s32 *)(*(s8 **)(*(s8 **)(p + 0x240) + 0x14)), 0.0f);
}
