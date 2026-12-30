#include "m2c_prelude.h"

extern void *g_render_data_base;
extern void *D_004284E8;

s32 func_002D2C60(void)
{
  s32 *new_var;
  new_var = (s32 *) (((s8 *) D_004284E8) + 0x20);
  if ((*((s8 *) (((s8 *) D_004284E8) + 0x3C))) != 0)
  {
    *((s32 *) (((s8 *) D_004284E8) + 0x20)) = 1;
  }
  if (((*new_var) != 0) && ((*((s16 *) (((s8 *) g_render_data_base) + 0x8984))) == 0))
  {
    return 1;
  }
  return 0;
}
