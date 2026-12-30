#include "m2c_prelude.h"

typedef struct { f32 a, b, c, d; } V4;
typedef struct { V4 x, y; } M2;
typedef void (*Fn)(M2 *);
extern Fn D_00421A10[];

void func_0021D270(s32 arg0, M2 *arg1)
{
  M2 m;
  M2 *p = &m;
  *p = *arg1;
  if (arg0 >= 0 && arg0 < 11)
  {
    D_00421A10[arg0](p);
  }
}
