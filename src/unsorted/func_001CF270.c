#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CF270(void *arg0, void *arg1)
{
  int new_var;
  void *temp_v1;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  temp_v1 = *((void **) (((s8 *) (new_var + g_render_data_base)) + 0x8974));
  *((f32 *) (((s8 *) temp_v1) + 0x17C0)) = (f32) (*((f32 *) (((s8 *) temp_v1) + 0x17C4)));
  return 1;
}
