#include "m2c_prelude.h"

M2C_UNK func_00134600();
void build_and_dispatch_render_records_from_source_graph(s32 a, s32 b, f32 c);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_0042838C;

void func_0026D290(void)
{
  s32 temp_a0;
  void *temp_s0;
  temp_a0 = *((s32 *) (((s8 *) D_0042838C) + 0x28));
  D_004282F8 = temp_a0;
  D_00428300 = 0x11401000;
  D_004282FC = 0;
  set_resource_translation_context(temp_a0, 0x11401000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  queue_zbuf_register_update(0, 1);
  temp_s0 = *((void **) (((s8 *) D_0042838C) + 0x24));
  push_render_state_record(0);
  load_default_render_state_record(0);
  build_and_dispatch_render_records_from_source_graph(*(((s32 *) (*((s32 *) (((s8 *) temp_s0) + 0x14)))) + ((s32) (*((s32 *) (((s8 *) D_0042838C) + 0x60))))), 1, (f32)*((s32 *) (((s8 *) D_0042838C) + 0x68)) * D_0042803C);
  pop_render_state_record();
  queue_zbuf_register_update(0, 0);
  func_00134600(0, 0);
}
