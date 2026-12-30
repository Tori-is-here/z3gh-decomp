#include "m2c_prelude.h"

extern u8 **g_render_data_base;

s32 func_001CEEC0(void *arg0, u8 *arg1)
{
  s32 *p = *(s32 **)(arg1 + 0x2C);
  s32 idx = p[0];
  u8 *obj = g_render_data_base[p[1] + 0x225D];
  if (idx >= 0 && idx < 0x16)
  {
    *(f32 *)(arg1 + 0x40) = ((f32 *)(obj + 0x654))[idx * 4];
  }
  else
  {
    *(f32 *)(arg1 + 0x40) = *(f32 *)(obj + 0x44);
  }
  return 1;
}
