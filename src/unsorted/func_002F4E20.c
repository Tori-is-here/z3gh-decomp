#include "m2c_prelude.h"

s32 func_00230260();
M2C_UNK advance_render_animation_node(s32 arg0, float arg1);
M2C_UNK set_resource_translation_context();
extern void *D_00410644[4];
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_00428538;

void func_002F4E20(void)
{
  s32 temp_a0;
  void *temp_s0;
  s8 *new_var;
  temp_s0 = D_00428538;
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x54));
  D_004282F8 = temp_a0;
  D_00428300 = 0x05000000;
  D_004282FC = 0;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x05000000);
  new_var = (s8 *) temp_s0;
  g_mode_render_context_reset_word_00427EB8 = 0;
  advance_render_animation_node(*((s32 *) (new_var + 4)), 1.0f);
  if (func_00230260(*((s32 *) (new_var + 4))) == 0xFF)
  {
    ((void (*)(void))D_00410644[0])();
  }
}
