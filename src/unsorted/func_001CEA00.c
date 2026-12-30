#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CEA00(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) (*((s16 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) (new_var + g_render_data_base)) + 0x8974)))) + 0x1CF4)))) + 0x12)));
  return 1;
}
