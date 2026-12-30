#include "m2c_prelude.h"

M2C_UNK func_002A6ED0();

s32 func_002AAA30(void *arg0, void *arg1)
{
  f32 v[4];
  f32 *p = *(f32 **)((s8 *)arg1 + 0x2C);
  s32 a = *(s32 *)((s8 *)p + 0x10);
  f32 y = p[1];
  s32 b = *(s32 *)((s8 *)p + 0xC);
  f32 x = p[0];
  v[0] = p[2];
  v[3] = 1.0f;
  v[1] = y;
  v[2] = x;
  func_002A6ED0(a, b, v);
  return 1;
}
