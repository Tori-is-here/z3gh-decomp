#include "m2c_prelude.h"

extern void *g_render_data_base;

s32 func_001D08C0(void *arg0, s32 *arg1)
{
  *arg1 = (s32) (0.5f + (*((f32 *) (((s8 *) g_render_data_base) + 0x8954))));
  return 1;
}
