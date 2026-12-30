#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CF890(void *arg0, void *arg1)
{
  void *temp_a0;
  int new_var;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a0) + 4))) * 4;
  *((f32 *) (((s8 *) (*((void **) (((s8 *) (new_var + g_render_data_base)) + 0x8974)))) + 0x1830)) = (f32) (*((f32 *) (((s8 *) temp_a0) + 0)));
  return 1;
}
