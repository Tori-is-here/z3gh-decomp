#include "m2c_prelude.h"

M2C_UNK func_00134600();
M2C_UNK func_002C89D0();
void advance_render_animation_node(s32 arg, float f);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_002CB690(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s8 *new_var;
  s32 temp_s0;
  s32 *temp_p;
  u8 *temp_s1;
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x30));
  new_var = (s8 *) temp_s1;
  temp_p = (s32 *) (((u8 *) temp_s1) + 4);
  temp_a0 = *((s32 *) (new_var + 4));
  D_004282F8 = temp_a0;
  D_00428300 = 0x2000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  temp_a0_2 = *temp_p;
  D_004282F8 = temp_a0_2;
  D_00428300 = 0x2000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0_2, 0x2000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  temp_s0 = *((s32 *) (new_var + 8));
  if (temp_s0 != 0)
  {
    advance_render_animation_node(temp_s0, 1.0f);
    collect_render_queue_records(temp_s0);
  }
  func_002C89D0(temp_s1);
  flush_render_queue_records();
  func_00134600(0, 0);
}
