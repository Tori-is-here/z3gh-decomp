#include "m2c_prelude.h"

M2C_UNK func_00210B90();
extern s32 g_render_data_base;

s32 func_002610A0(void *arg0, void *arg1)
{
  void *temp_a1;
  int new_var;
  temp_a1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a1) + 4))) * 4;
  func_00210B90(*((s32 *) (((s8 *) temp_a1) + 8)), *((s32 *) (((s8 *) (new_var + g_render_data_base)) + 0x8974)), *((s32 *) (((s8 *) temp_a1) + 0)));
  return 1;
}
