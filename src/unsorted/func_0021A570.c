#include "m2c_prelude.h"

typedef struct { f32 a, b, c, d; } V4;
typedef struct { V4 x, y; f32 z0, z1, z2; } M2;
extern void (*D_004212A0[17])(M2 *);

void func_0021A570(s32 arg0, M2 *arg1)
{
  M2 m;
  M2 *p = &m;
  *p = *arg1;
  if (arg0 >= 0 && arg0 < 17)
  {
    D_004212A0[arg0](p);
  }
}
