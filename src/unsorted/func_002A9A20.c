#include "m2c_prelude.h"

M2C_UNK func_002A7D00();
M2C_UNK func_002A7D10();
M2C_UNK func_002A7D20();
M2C_UNK func_002A7D40();

s32 func_002A9A20(void *arg0, void *arg1)
{
  s32 temp_s0;
  s32 temp_s1;
  s32 temp_s2;
  s32 new_var;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 8));
  new_var = temp_s0;
  temp_s1 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 0));
  temp_s2 = new_var;
  func_002A7D40(*((s32 *) (((s8 *) temp_v0) + 0xC)));
  func_002A7D00(temp_s2);
  func_002A7D20(temp_s1);
  func_002A7D10(temp_s0);
  return 1;
}
