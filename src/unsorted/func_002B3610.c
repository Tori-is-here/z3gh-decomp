#include "m2c_prelude.h"

typedef struct { s32 a; f32 b; f32 c; s32 d; s32 e; s32 f; s32 g; } S;
void func_00145330(s32, s32, s32, s32, f32, f32, f32);

s32 func_002B3610(void *arg0, void *arg1)
{
  S *p = *(S **)((s8 *)arg1 + 0x2C);
  func_00145330(p->g, p->f, p->e, p->d, p->c, p->b, (f32)p->a);
  return 1;
}
