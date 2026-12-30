#include "m2c_prelude.h"

void func_002115A0(f32 arg0, s32 arg1);

s32 func_00262B30(void *arg0, void *arg1)
{
  long new_var;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = *((s32 *) (((s8 *) temp_v0) + 4));
  func_002115A0(*((f32 *) temp_v0), new_var);
  return 1;
}
