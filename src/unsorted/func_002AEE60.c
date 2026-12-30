#include "m2c_prelude.h"

M2C_UNK func_00134600();
f32 func_002B7BA0();
M2C_UNK advance_render_animation_node(s32, f32);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK query_render_animation_mask(s32, f32);
M2C_UNK set_render_runtime_word_00231E00();
M2C_UNK set_resource_translation_context();
extern s32 D_00427CB0;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428480;
extern s8 D_00428484;
extern s16 D_004960B4[];
extern M2C_UNK D_0049C020[];
extern s8 D_004C6F10[];
extern void func_002AEC40();

void func_002AEE60(u8 *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_a0;
  u32 temp_s2;
  s8 *new_var;
  u8 *temp_a1;
  u8 *temp_s0;
  temp_s0 = D_00428480;
  func_00134600(0, 0);
  new_var = (s8 *) temp_s0;
  set_render_runtime_word_00231E00(*D_004960B4);
  temp_a0 = *((s32 *) (new_var + 0x78));
  D_004282F8 = temp_a0;
  D_00428300 = 0x890000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x890000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  g_mode_render_context_reset_word_00427EB8 = 0;
  temp_s2 = *((s32 *) (new_var + 0x80));
  push_render_state_record(0);
  push_render_state_record(0);
  advance_render_animation_node(temp_s2, 1.0f);
  pop_render_state_record();
  collect_render_queue_records(temp_s2);
  pop_render_state_record();
  flush_render_queue_records();
  *((f32 *) (new_var + 0x98)) = (f32) ((*((f32 *) (new_var + 0x98))) + func_002B7BA0());
  query_render_animation_mask(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x74)))) + 0x1C))) + ((*((s32 *) (new_var + 0x90))) * 4))), *((f32 *) (new_var + 0x98)));
  if (!((*((f32 *) (new_var + 0x98))) < 30.0f))
  {
    new_var++;
    new_var -= 1;
    var_v1 = &func_002AEC40;
    *((f32 *) (new_var + 0x98)) = 0.0f;
    *((M2C_UNK **)(arg0 + 0x1C)) = var_v1 == 0 ? 0 : var_v1;
    if (D_00427CB0 != (-1))
    {
      temp_a1 = (&(*(new_var = D_0049C020))) + ((*D_004C6F10) * 0x1210);
      *((s32 *) (((s8 *) temp_a1) + 0x1254)) = (s32) D_00427CB0;
      *((s32 *) (((s8 *) temp_a1) + 0x1258)) = (s32) D_00427CB0;
      D_00427CB0 = -1;
      D_00428484 = 1;
    }
  }
}
