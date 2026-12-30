#include "m2c_prelude.h"

M2C_UNK func_00134600();
s64 func_00282AF0();
M2C_UNK func_002831D0();
M2C_UNK func_002C88C0();
M2C_UNK func_002C89D0();
M2C_UNK func_002C96B0();
void advance_render_animation_node(s32, float);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_002CB430();

void func_002CA080(void *arg0)
{
  s8 *new_var;
  void (*var_v1)();
  s32 temp_a0;
  short new_var2;
  s32 temp_a0_2;
  s32 temp_s2;
  unsigned int temp_a1;
  void *temp_s0;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + (4 & 0xFFFFFFFFu)));
  D_004282F8 = temp_a0;
  D_00428300 = 0x2000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) temp_s0) + 4));
  D_004282F8 = temp_a0_2;
  D_00428300 = 0x2000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0_2, 0x2000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  temp_s2 = *((s32 *) (((s8 *) temp_s0) + 8));
  if (temp_s2)
  {
    advance_render_animation_node(temp_s2, 1.0f);
    collect_render_queue_records(temp_s2);
  }
  func_002C89D0(temp_s0);
  flush_render_queue_records();
  new_var = (s8 *) temp_s0;
  func_00134600(0, 0);
  if ((((s64) (func_00282AF0(*((s32 *) (new_var + 0xA0))) << 0x38)) >> 0x38) < 8)
  {
    return;
  }
  {
    func_002831D0(*((s32 *) (new_var + 0xA0)));
    *((s32 *) (new_var + 0xA0)) = 0;
    temp_a1 = ((*((u8 *) (new_var + 0xC1))) & 0xFFFFu) - 1;
    *((u8 *) (new_var + 0xC1)) = temp_a1;
    *((s32 *) (new_var + 0xD8)) = 0x41F00000;
    *((s8 *) (((s8 *) temp_s0) + 0xC4)) = 5;
    func_002C88C0(temp_s0, temp_a1);
    func_002C96B0(temp_s0);
    var_v1 = &func_002CB430;
    if (func_002CB430 == 0)
    {
      var_v1 = 0;
    }
    else
    {
      var_v1 = func_002CB430;
    }
    *((void (**)()) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}
