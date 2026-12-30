#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CE7D0(void *arg0, void *arg1)
{
  void *temp_v1;
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  temp_v1 = *((void **) (((s8 *) (new_var + g_render_data_base)) + 0x8974));
  *((s32 *) arg1) = 0;
  if ((*((s8 *) (((s8 *) temp_v1) + 0x1FF8))) > (0 - 1))
  {
    *((s32 *) arg1) = *((s8 *) (((s8 *) temp_v1) + 0x2013));
  }
  return 1;
}
