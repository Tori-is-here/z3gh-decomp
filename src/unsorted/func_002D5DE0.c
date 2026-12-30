#include "m2c_prelude.h"

M2C_UNK func_001F6B60();
M2C_UNK func_001F6BE0();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;

void func_002D5DE0(void *arg0)
{
  u8 *p = ((u8 *) arg0) + 0x30;
  g_mode_render_context_reset_word_00427EB8 = 0;
  if ((!arg0) && (!arg0))
  {
  }
  set_resource_translation_context(*((s32 *) (((s8 *) arg0) + 0x34)), 0x02003000);
  func_001F6BE0(arg0);
  dispatch_descriptor_record_phase_callbacks(*((s32 *) (p + 8)));
  func_001F6B60(arg0);
}
