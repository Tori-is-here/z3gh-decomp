#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CCB00(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((f32 *) (((s8 *) arg1) + 0x40)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) (new_var + g_render_data_base)) + 0x8974)))) + 0x1AD8)));
  return 1;
}
