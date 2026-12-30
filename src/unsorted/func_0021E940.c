#include "m2c_prelude.h"

extern u8 *D_00427A04;
extern u8 *g_render_data_base;

s32 func_0021E940(s32 arg0)
{
  s32 var_v0;
  u8 *var_a2;
  if (arg0 == (-1))
  {
    return -1;
  }
  var_v0 = 0;
  if (0 < (*((s32 *) (((s8 *) g_render_data_base) + 0x8918))))
  {
    var_a2 = D_00427A04;
    loop_5:
    if (arg0 == (*((s16 *) (((s8 *) var_a2) + 0x3E))))
    {
      return var_v0;
    }

    var_v0 += 1;
    var_a2 += 0x1E0;
    if (var_v0 >= (*((s32 *) (((s8 *) g_render_data_base) + 0x8918))))
    {
      goto block_10;
    }
    goto loop_5;
  }
  block_10:
  return -1;

}
