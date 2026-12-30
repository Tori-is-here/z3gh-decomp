#include "m2c_prelude.h"

extern f32 D_00469C90[];
extern f32 D_00469C94[];
extern f32 D_00469C98[];
extern s32 D_00469C9C[];
extern s32 D_00469CA0[];
extern f32 D_00469CA4[];
extern f32 D_00469CA8[];
extern f32 D_00469CAC[];

s32 func_001CF960(void *arg0, void *arg1)
{
  void *p;
  f32 a, b, c, d, e, f;
  s32 v;
  p = *((void **) (((s8 *) arg1) + 0x2C));
  a = *((f32 *) (((s8 *) p) + 0));
  b = *((f32 *) (((s8 *) p) + 4));
  c = *((f32 *) (((s8 *) p) + 8));
  d = *((f32 *) (((s8 *) p) + 12));
  e = *((f32 *) (((s8 *) p) + 16));
  f = *((f32 *) (((s8 *) p) + 20));
  v = *((s32 *) (((s8 *) p) + 24));
  D_00469CA0[0] = v;
  D_00469CA4[0] = c;
  D_00469C90[0] = f;
  D_00469C94[0] = e;
  D_00469C98[0] = d;
  D_00469C9C[0] = 0x3F800000;
  D_00469CA8[0] = b;
  D_00469CAC[0] = a;
  return 1;
}
