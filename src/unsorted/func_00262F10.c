#include "m2c_prelude.h"

M2C_UNK func_0024A3A0();
extern s32 g_render_data_base;

s32 func_00262F10(void *arg0, void *arg1)
{
  void *temp_a0;
  int new_var;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a0) + 4))) * 4;
  func_0024A3A0(*((s32 *) (((s8 *) (new_var + g_render_data_base)) + 0x8974)), *((s32 *) (((s8 *) temp_a0) + 0)));
  return 1;
}
