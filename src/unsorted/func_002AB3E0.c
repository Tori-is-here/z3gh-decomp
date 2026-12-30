#include "m2c_prelude.h"

f32 func_002A7A80();

s32 func_002AB3E0(void *arg0, void *arg1)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  *((s32 *) (((s8 *) arg1) + 0)) = func_002A7A80(*((s32 *) (((s8 *) temp_v0) + 4)), *((s32 *) (((s8 *) temp_v0) + 0)), 0);
  return 1;
}
