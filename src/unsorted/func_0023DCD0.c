#include "m2c_prelude.h"

M2C_UNK func_0023C900(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4);
s32 acquire_render_record_buffer(s32 arg0, f32 arg1);
M2C_UNK build_render_record_from_timeline(s32 arg0, s32 arg1, f32 arg2);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK set_resource_translation_context();
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_0023DCD0(u8 *arg0, u32 arg1)
{
  s8 *new_var2;
  s8 *new_var;
  s32 temp_a0;
  u8 *temp_s0;
  temp_s0 = D_00427A04;
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x1110));
  D_004282F8 = temp_a0;
  D_00428300 = 0x04010000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x04010000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  push_render_state_record(0);
  new_var2 = (s8 *) arg0;
  load_default_render_state_record(0);
  func_0023C900(arg0 + 0xC, (*((s32 *) (new_var2 + 4))) ^ 1, *((s32 *) (new_var2 + 8)), arg1, *((f32 *) (new_var2 + 0)));
  new_var = new_var2;
  new_var = new_var + 0x1C;
  if (!((*((s32 *) (new_var2 + 4))) & 1))
  {
    pop_render_state_record();
  }
  if ((*((s32 *) new_var)) != 0)
  {
    push_render_state_record(0);
    build_render_record_from_timeline(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0x1114)))) + 0x1C))) + ((arg1 + ((((*((s32 *) (new_var2 + 4))) ^ 1) * 3) + 0x46)) * 4))), *((s32 *) new_var), *((f32 *) (new_var2 + 0)));
    pop_render_state_record();
  }
  else
  {
    *((s32 *) (new_var2 + 0x1C)) = acquire_render_record_buffer(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0x1114)))) + 0x1C))) + ((arg1 + ((((*((s32 *) (new_var2 + 4))) ^ 1) * 3) + 0x46)) * 4))), *((f32 *) (new_var2 + 0)));
  }
  if ((*((s32 *) (new_var2 + 4))) & 1)
  {
    pop_render_state_record();
  }
}
