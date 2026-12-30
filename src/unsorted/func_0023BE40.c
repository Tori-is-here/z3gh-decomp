#include "m2c_prelude.h"

M2C_UNK func_002580A0();
M2C_UNK advance_render_animation_node(void *, float);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK retire_tcb_record();
M2C_UNK set_resource_translation_context();
extern void *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_00428304;
extern s32 D_00428320;
extern s32 D_00541C20[];

void func_0023BE40(void *arg0)
{
  f32 temp_f1;
  volatile int new_var3;
  s8 *new_var2;
  s32 *temp_s0;
  s32 temp_a0;
  s32 temp_a0_2;
  s8 *new_var;
  void *temp_v1;
  int new_var4;
  int new_var5;
  new_var2 = (s8 *) D_00427A04;
  new_var2 = new_var2 + 0x1110;
  new_var = (s8 *) arg0;
  *((f32 *) (new_var + 0)) = (f32) ((*((f32 *) (new_var + 0))) + D_00428304);
  if ((*((void **) (new_var + 0x10))) != ((void *) 0))
  {
    temp_a0 = *((s32 *) new_var2);
    D_004282F8 = temp_a0;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x04010000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    advance_render_animation_node(*((void **) (new_var + 0x10)), 1.0f);
    pop_render_state_record();
    func_002580A0(*((s32 *) (new_var + 0x28)), ((u8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x10)))) + 0x30)))) + 0x40);
    if ((*((s32 *) (new_var + 0xC))) == 0x1C)
    {
      temp_v1 = *((void **) (((s8 *) (*((void **) (new_var + 0x10)))) + 0x30));
      temp_f1 = *((f32 *) (((s8 *) temp_v1) + 0x40));
      *((f32 *) (((s8 *) temp_v1) + 0x40)) = (f32) (*((f32 *) (((s8 *) temp_v1) + 0x48)));
      *((f32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (new_var + 0x10)))) + 0x30)))) + 0x48)) = temp_f1;
    }
    new_var5 = *((s32 *) (((s8 *) (*((void **) (new_var + 0x10)))) + 8));
    if ((new_var5 == 0xFF) && ((new_var4 = *((s32 *) (new_var + 0xC))), D_00428320 != 0))
    {
      temp_s0 = &D_00541C20[new_var4];
      temp_a0_2 = *temp_s0;
      if (temp_a0_2 != 0)
      {
        retire_tcb_record(temp_a0_2);
        *temp_s0 = 0;
      }
    }
  }
}
