#include "m2c_prelude.h"

extern M2C_UNK D_004284B8;

s32 func_002B1AC0(s32 **arg0, s32 *arg1)
{
  f32 tmp = ((f32 *)&D_004284B8)[*(*arg0)];
  *arg1 = (s32)(0.5f + tmp);
  return 1;
}
