#include "m2c_prelude.h"

void func_00145D20(s32 a0, s32 a1, f32 f);

s32 func_002B32F0(void *arg0, void *arg1)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  func_00145D20(*((s32 *) (((s8 *) temp_v0) + 4)), 0, *((f32 *) temp_v0));
  return 1;
}
