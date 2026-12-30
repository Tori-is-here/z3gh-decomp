#include "m2c_prelude.h"

extern void *D_00543284[8];

s32 func_0025FAC0(void *arg0, void *arg1)
{
  s32 new_var;
  new_var = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  if (D_00543284[0] != ((void *) 0))
  {
    *(f32 *) (((s8 *) D_00543284[0]) + 0x3C) = (f32) new_var;
  }
  return 1;
}
