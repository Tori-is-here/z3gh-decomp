#include "m2c_prelude.h"

extern s32 D_00427A04;
extern u8 *g_render_data_base;

s32 find_character_animation_scale_key_index(s32 arg0)
{
  s32 new_var;
  s32 new_var2;
  s32 var_v0;
  var_v0 = 0;
  new_var = D_00427A04;
  if (0 < (*((s32 *) (((s8 *) g_render_data_base) + 0x8918))))
  {
    loop_2:
    if ((*((s8 *) (((s8 *) (new_var + var_v0)) + 0xF20))) == (new_var2 = arg0))
    {
      return var_v0;
    }

    var_v0 += 1;
    if (var_v0 >= (*((s32 *) (((s8 *) g_render_data_base) + 0x8918))))
    {
      goto block_6;
    }
    goto loop_2;
  }
  block_6:
  return -1;

}
