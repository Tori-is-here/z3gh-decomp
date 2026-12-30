#include "m2c_prelude.h"

s32 func_002A7360(s32, s32, s32, f32 *);

typedef struct { f32 x, y, z; s32 a, b, c; } S;

s32 func_002AB1F0(void *arg0, void *arg1)
{
  f32 v[4];
  S *p = *(S **)((s8 *)arg1 + 0x2C);
  s32 c = p->c;
  f32 y = p->y;
  s32 b = p->b;
  f32 x = p->x;
  s32 a = p->a;
  v[0] = p->z;
  v[3] = 1.0f;
  v[1] = y;
  v[2] = x;
  func_002A7360(c, b, a, v);
  return 1;
}
