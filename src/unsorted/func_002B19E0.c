#include "m2c_prelude.h"

extern M2C_UNK func_002B19B0[];

s32 func_002B19E0(u8 *arg0, u8 *arg1)
{
  f32 *p = *((f32 **) (arg1 + 0x2C));
  if ((s32) *p <= 0)
  {
    return 1;
  }
  *((M2C_UNK **) (arg0 + 0x10)) = &(*func_002B19B0);
  return 3;
}
