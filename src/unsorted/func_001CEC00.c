#include "m2c_prelude.h"

extern s32 g_render_data_base;

s32 func_001CEC00(void *arg0, s32 *arg1)
{
  s32 idx = **(s32 **)((s8 *)arg1 + 0x2C);
  void *p = ((void **)((s8 *)g_render_data_base + 0x8974))[idx];
  *arg1 = (s32)*(float *)((s8 *)p + 0x17c4);
  return 1;
}
