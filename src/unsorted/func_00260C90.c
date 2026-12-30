#include "m2c_prelude.h"

M2C_UNK func_00210410();

s32 func_00260C90(void *arg0, void *arg1)
{
  f32 sp20[4];
  func_00210410(*(*((s32 **) (((s8 *) arg1) + 0x2C))), sp20);
  *((f32 *) (((s8 *) arg1) + 0x40)) = sp20[1];
  return 1;
}
