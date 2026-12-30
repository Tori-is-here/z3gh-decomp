#include "m2c_prelude.h"

void func_001B25E0(s32 arg0, f32 arg1, f32 arg2);

s32 func_001CC880(void *arg0, void *arg1)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  func_001B25E0(1, *((f32 *) (((s8 *) temp_v0) + 4)), *((f32 *) (((s8 *) temp_v0) + 0)));
  return 1;
}
