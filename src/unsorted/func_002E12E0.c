#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
extern u8 *g_mode_reset_word_00428500;

void func_002E12E0(void)
{
  u8 *p = g_mode_reset_word_00428500;
  s32 index;
  *(s32 *)(p + 0x80) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0xd8), 0.0f);
  *(s32 *)(p + 0xA0) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0x324), 0.0f);
  *(s32 *)(p + 0xA4) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0x11c), 0.0f);
  *(s32 *)(p + 0xA8) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0x120), 0.0f);
  *(s32 *)(p + 0x84) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0xfc), 0.0f);
  *(s32 *)(p + 0x88) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0x100), 0.0f);
  *(s32 *)(p + 0x8c) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0x104), 0.0f);
  *(s32 *)(p + 0x90) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)(p + 16) + 0x1C) + 0x108), 0.0f);
  index = **(s16 **)(p + 0x400) + 0x50;
  *(s32 *)(p + 0x94) = acquire_render_record_node(((s32 *)*(u8 **)(*(u8 **)(p + 16) + 0x1C))[index], 0.0f);
  index = **(s16 **)(p + 0x404) + 0x5d;
  *(s32 *)(p + 0x98) = acquire_render_record_node(((s32 *)*(u8 **)(*(u8 **)(p + 16) + 0x1C))[index], 0.0f);
  index = **(s16 **)(p + 0x408) + 0x58;
  *(s32 *)(p + 0x9c) = acquire_render_record_node(((s32 *)*(u8 **)(*(u8 **)(p + 16) + 0x1C))[index], 0.0f);
}
