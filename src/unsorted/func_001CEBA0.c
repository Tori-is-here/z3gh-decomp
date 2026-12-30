#include "m2c_prelude.h"

extern void **g_render_data_base;

s32 func_001CEBA0(void *arg0, void *arg1)
{
  f32 var_f0;
  void *temp_v0;
  temp_v0 = ((void **)((u8 *)g_render_data_base + 0x8974))[*(*((s32 **) (((s8 *) arg1) + 0x2C)))];
  if (*((f32 *) (((s8 *) temp_v0) + 0x1A40)) > 0.0f)
  {
    var_f0 = *((f32 *) (((s8 *) temp_v0) + 0x17D8));
  }
  else
  {
    var_f0 = *((f32 *) (((s8 *) temp_v0) + 0x17D4));
  }
  *((s32 *) arg1) = (s32) var_f0;
  return 1;
}
