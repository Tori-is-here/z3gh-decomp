#include "m2c_prelude.h"

M2C_UNK func_00210590();

s32 func_00260D40(void *arg0, void *arg1)
{
  void *temp_v0;
  unsigned long new_var;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = *((s32 *) (((s8 *) temp_v0) + 0));
  func_00210590(*((s32 *) (((s8 *) temp_v0) + 4)), new_var);
  return 1;
}
