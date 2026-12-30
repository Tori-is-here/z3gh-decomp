#include "m2c_prelude.h"

M2C_UNK func_002A6E30();

typedef struct { f32 x, y, z; s32 a; s32 b; } S;

s32 func_002AA950(void *arg0, void *arg1)
{
  f32 v[4];
  S *p = *(S **)((s8 *)arg1 + 0x2C);
  s32 b = p->b;
  f32 y = p->y;
  s32 a = p->a;
  f32 x = p->x;
  v[0] = p->z;
  v[3] = 1.0f;
  v[1] = y;
  v[2] = x;
  func_002A6E30(b, a, v);
  return 1;
}
