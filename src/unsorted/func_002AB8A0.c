#include "m2c_prelude.h"

s32 func_002A7DC0();
s32 func_002A7DD0();
M2C_UNK func_002A7DE0();

s32 func_002AB8A0(void *arg0, u8 *arg1)
{
  s32 temp_v0;
  s32 var_s0;
  var_s0 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  temp_v0 = func_002A7DC0();
  if (temp_v0 <= var_s0)
  {
    var_s0 = temp_v0 - 1;
  }
  if (var_s0 < 0)
  {
    var_s0 += temp_v0;
  }
  if (func_002A7DD0() < var_s0)
  {
    func_002A7DE0(var_s0);
  }
  return 1;
}
