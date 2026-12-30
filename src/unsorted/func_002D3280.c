#include "m2c_prelude.h"

extern void *g_render_data_base;
extern void *D_004284E8;

s32 func_002D3280(void)
{
  void *new_var;
  s8 *new_var2;
  new_var = D_004284E8;
  new_var2 = ((s8 *) new_var) + 0x20;
  if ((*((s16 *) (((s8 *) (*((void **) (((s8 *) D_004284E8) + 0)))) + 0xCAC))) == 4)
  {
    *((s32 *) (((s8 *) D_004284E8) + 0x20)) = (s32) (((f32) (*((s32 *) (((s8 *) D_004284E8) + 0x20)))) + (*((f32 *) (((s8 *) g_render_data_base) + 0x8930))));
  }
  if (!(((f32) (*((s32 *) new_var2))) < 120.0f))
  {
    return 1;
  }
  return 0;
}
