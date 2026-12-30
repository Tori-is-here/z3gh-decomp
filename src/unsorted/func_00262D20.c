#include "m2c_prelude.h"

s32 func_0024A2D0();
extern s32 g_render_data_base;

s32 func_00262D20(u8 *arg0)
{
  int new_var;
  new_var = (*((s8 *) (((s8 *) arg0) + 0x28))) * 4;
  if (func_0024A2D0(*((s32 *) (((s8 *) (new_var + g_render_data_base)) + 0x8974))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
    return 1;
  }
  return 3;
}
