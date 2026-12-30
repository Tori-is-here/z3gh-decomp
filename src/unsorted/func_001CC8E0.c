#include "m2c_prelude.h"

extern void *g_render_data_base;

int func_001CC8E0(void)
{
  u8 *new_var;
  new_var = g_render_data_base;
  *((s8 *) (new_var + 0x8AF2)) = 1;
  *((s8 *) (new_var + 0x8AF3)) = -1;
  *((s32 *) (new_var + 0x895C)) = 0;
  return 1;
}
