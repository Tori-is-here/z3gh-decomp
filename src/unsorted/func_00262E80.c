#include "m2c_prelude.h"

s32 func_0024A2D0();
extern s32 g_render_data_base;

s32 func_00262E80(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = func_0024A2D0(*((s32 *) (((s8 *) (new_var + g_render_data_base)) + 0x8974)));
  return 1;
}
