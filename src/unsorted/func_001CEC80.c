#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CEC80(void *arg0, void *arg1)
{
  int new_var;
  new_var = ((*((s32 **) (((s8 *) arg1) + 0x2C)))[1]) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (new_var + g_render_data_base)) + 0x8974)))) + 0xb70)));
  return 1;
}
