#include "m2c_prelude.h"

extern void *g_render_data_base;

s32 func_001B26C0(void)
{
  if (g_render_data_base == ((void *) 0))
  {
    return 0;
  }
  *((s32 *) (((s8 *) g_render_data_base) + 0x8954)) = 0;
  return 0;
}
