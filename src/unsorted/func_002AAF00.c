#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { f32 a, b, c; s32 d; s32 e; } Obj;

s32 func_002A7140(s32, s32, Vec4 *);

s32 func_002AAF00(void *arg0, void *arg1)
{
  Vec4 v;
  Obj *o = *(Obj **)((s8 *)arg1 + 0x2C);
  s32 e = o->e;
  f32 b = o->b;
  s32 d = o->d;
  f32 a = o->a;
  v.x = o->c;
  v.w = 1.0f;
  v.y = b;
  v.z = a;
  func_002A7140(e, d, &v);
  return 1;
}
