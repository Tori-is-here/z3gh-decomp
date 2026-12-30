#include "m2c_prelude.h"

typedef struct { f32 x, y, z; s32 a; s32 b; } S;
typedef struct { u8 pad[0x2C]; S *s; } O;

void func_002A7210(s32, s32, f32 *);

s32 func_002AAFC0(void *arg0, O *arg1)
{
  f32 v[4];
  S *s = arg1->s;
  s32 b = s->b;
  f32 y = s->y;
  s32 a = s->a;
  f32 x = s->x;
  v[0] = s->z;
  *(s32 *)&v[3] = 0x3F800000;
  v[1] = y;
  v[2] = x;
  func_002A7210(b, a, v);
  return 1;
}
