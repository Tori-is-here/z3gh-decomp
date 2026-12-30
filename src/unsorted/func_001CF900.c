#include "m2c_prelude.h"

extern f32 D_00469C90[];
extern f32 D_00469C94[];
extern f32 D_00469C98[];
extern s32 D_00469C9C[];
extern s32 D_00469CA0[];
extern f32 D_00469CA4[];

s32 func_001CF900(void *arg0, void *arg1)
{
  void *p;
  f32 x, y, z, w;
  s32 v;
  p = *((void **)((s8 *)arg1 + 0x2C));
  x = *(f32 *)((s8 *)p + 0);
  y = *(f32 *)((s8 *)p + 4);
  z = *(f32 *)((s8 *)p + 8);
  w = *(f32 *)((s8 *)p + 12);
  v = *(s32 *)((s8 *)p + 16);
  D_00469CA0[0] = v;
  D_00469CA4[0] = x;
  D_00469C90[0] = w;
  D_00469C94[0] = z;
  D_00469C98[0] = y;
  D_00469C9C[0] = 0x3F800000;
  return 1;
}
