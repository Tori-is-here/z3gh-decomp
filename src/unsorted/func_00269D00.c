#include "m2c_prelude.h"
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282F8, D_004282FC, D_00428300;
void func_00269D00(u8 *arg0)
{
 s32 temp_a0;
 s32 var_s1;
 u8 *var_s0;
 temp_a0 = *(s32 *)(arg0 + 4);
 D_004282F8 = temp_a0;
 D_00428300 = 0x1000;
 D_004282FC = 0;
 set_resource_translation_context(temp_a0, 0x1000);
 g_mode_render_context_reset_word_00427EB8 = 0;
 *(s32 *)(arg0 + 0x54) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)arg0 + 0x1C) + 0xF0), 0.0f);
 *(s32 *)(arg0 + 0x58) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)arg0 + 0x1C) + 0x114), 0.0f);
 var_s1 = 0;
 if (0 < *(u8 *)(arg0 + 0x97)) {
  var_s0 = arg0;
  do {
   *(s32 *)(var_s0 + 0x5C) = acquire_render_record_node(((s32 *)*(u8 **)(*(u8 **)arg0 + 0x1C))[*(u8 *)(arg0 + 0x99) + var_s1], 0.0f);
   var_s1 += 1;
   var_s0 += 4;
  } while (var_s1 < *(u8 *)(arg0 + 0x97));
 }
 *(s32 *)(arg0 + 0x78) = build_render_node_from_source(*(s32 *)(*(u8 **)(*(u8 **)arg0 + 0x14) + 0xC), 0.0f);
 *(s32 *)(arg0 + 0x7C) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)arg0 + 0x1C) + 0xE4), 0.0f);
 *(s32 *)(arg0 + 0x88) = acquire_render_record_node(*(s32 *)(*(u8 **)(*(u8 **)arg0 + 0x1C) + 0x140), 0.0f);
}
