#include "m2c_prelude.h"

M2C_UNK func_00210F40();
M2C_UNK retire_tcb_record();
extern s8 D_00428074;
extern void *g_render_data_base;

void func_00261590(void *arg0)
{
  f32 temp_f1;
  s8 *new_var;
  f32 var_f1;
  s32 var_v0;
  void *new_var2;
  unsigned char new_var3;
  new_var2 = ((u8 *) arg0) + 0x30;
  if (g_render_data_base != ((void *) 0))
  {
    var_v0 = *((s32 *) (((s8 *) g_render_data_base) + 0x892C));
  }
  else
  {
    var_v0 = 0;
  }
  new_var = (s8 *) new_var2;
  if ((var_v0 == 0) && ((*((f32 *) (((s8 *) new_var2) + 8))) != (-1.0f)))
  {
    if (((D_00428074 && D_00428074) && D_00428074) != 0U)
    {
    }
    if (g_render_data_base != ((void *) 0))
    {
      var_f1 = *((f32 *) (((s8 *) g_render_data_base) + 0x8930));
    }
    else
    {
      new_var2 = new_var2;
      var_f1 = (D_00428074 != 3) ? 1.0f : 1.2f;
      new_var = (s8 *) new_var2;
    }
    temp_f1 = (*((f32 *) (((s8 *) new_var2) + 4))) + var_f1;
    *((f32 *) (new_var + 4)) = temp_f1;
    if (!(temp_f1 < (*((f32 *) (new_var + 8)))))
    {
      retire_tcb_record();
    }
  }
  func_00210F40(*((s32 *) (((s8 *) arg0) + 0x30)));
}
