#include "m2c_prelude.h"

M2C_UNK func_0020CD70();
s32 func_0020CDB0();
M2C_UNK func_0020CE20();
M2C_UNK retire_tcb_record();
extern s8 D_00428074;
extern void *g_render_data_base;

void func_00261790(void *arg0)
{
  s8 *new_var;
  f32 var_f1;
  s32 var_v0;
  void *temp_s0;
  temp_s0 = ((u8 *) arg0) + 0x30;
  if (g_render_data_base != ((void *) 0))
  {
    var_v0 = *((s32 *) (((s8 *) g_render_data_base) + 0x892C));
  }
  else
  {
    var_v0 = 0;
  }
  new_var = (s8 *) temp_s0;
  if ((var_v0 == 0) && ((*((f32 *) (new_var + 8))) != (-1.0f)))
  {
    if (g_render_data_base != ((void *) 0))
    {
      var_f1 = *((f32 *) (((s8 *) g_render_data_base) + 0x8930));
    }
    else
    {
      if (D_00428074 != 3)
      {
        var_f1 = 1.0f;
      }
      else
      {
        var_v0 = (var_f1 = 1.2f);
      }
      var_f1 = var_f1;
      temp_s0 = ((u8 *) arg0) + 0x30;
    }
    *((f32 *) (((s8 *) temp_s0) + 4)) = (f32) ((*((f32 *) (new_var + 4))) + var_f1);
    if ((func_0020CDB0(*((s32 *) (((s8 *) arg0) + 0x30))) != 0) || (!((*((f32 *) (new_var + 4))) < (*((f32 *) (((s8 *) temp_s0) + 8))))))
    {
      func_0020CE20(*((s32 *) (((s8 *) arg0) + 0x30)));
      retire_tcb_record(arg0);
    }
  }
  func_0020CD70(*((s32 *) (((s8 *) arg0) + 0x30)));
}
