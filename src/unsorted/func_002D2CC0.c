#include "m2c_prelude.h"

extern void *g_render_data_base;
extern void *D_004284E8;

s32 func_002D2CC0(void)
{
  s32 *new_var;
  s8 *new_var2;
  void *temp_a1;
  s8 *base = (s8 *) D_004284E8;
  new_var2 = base + 0x20;
  temp_a1 = *((void **) base);
  new_var = (s64 *) new_var2;
  if ((*((s16 *) (((s8 *) temp_a1) + 0xCAE))) == 0x32)
  {
    *((s8 *) (base + 0x30)) = (s8) (*((s32 *) (((s8 *) temp_a1) + 0xBA4)));
  }
  if ((*((s8 *) (base + 0x3B))) != 0)
  {
    *new_var = 1;
  }
  if (((*((s32 *) new_var2)) != 0) && ((*((s16 *) (((s8 *) g_render_data_base) + 0x8984))) == 0))
  {
    return 1;
  }
  return 0;
}
