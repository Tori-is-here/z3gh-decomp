#include "m2c_prelude.h"

M2C_UNK func_002112E0();
extern s8 D_00428074;
extern void *g_render_data_base;

s32 func_00262770(void *arg0)
{
  f32 temp_f1;
  f32 var_f1;
  s32 var_v0;
  s8 *new_var;
  var_v0 = 0;
  if (g_render_data_base != ((void *) 0))
  {
    var_v0 = *((s32 *) (((s8 *) g_render_data_base) + 0x892C));
  }
  new_var = (s8 *) arg0;
  if (var_v0 == 0)
  {
    if ((*((f32 *) (new_var + 0x30))) != (-1.0f))
    {
      var_v0 = 1.2f;
      if (g_render_data_base != ((void *) 0))
      {
        var_f1 = *((f32 *) (((s8 *) g_render_data_base) + 0x8930));
      }
      else
      {
        if (!(D_00428074 != 3))
        {
          var_f1 = 1.2f;
        }
        else
        {
          var_f1 = 1.0f;
        }
        var_f1 = var_f1;
        new_var = (s8 *) arg0;
      }
      temp_f1 = (*((f32 *) (new_var + 0x2C))) + var_f1;
      *((f32 *) (new_var + 0x2C)) = temp_f1;
      if (!(temp_f1 < (*((f32 *) (new_var + 0x30)))))
      {
        *((s32 *) (new_var + 0x10)) = 0;
        return 1;
      }
      goto block_11;
      *((f32 *) (new_var + 0x2C)) = temp_f1;
    }
    block_11:
    func_002112E0(*((s8 *) (new_var + 0x2A)));

    goto block_12;
  }
  block_12:
  return 3;

}
