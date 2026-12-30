#include "m2c_prelude.h"

extern void *g_render_data_base;

s32 func_001CC8B0(void)
{
  s8 *new_var;
  new_var = (s8 *) g_render_data_base;
  *((s8 *) (new_var + 0x8AF2)) = 0;
  *((s8 *) (new_var + 0x8AF3)) = -1;
  return 1;
}
