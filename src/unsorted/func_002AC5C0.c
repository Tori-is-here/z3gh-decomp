#include "m2c_prelude.h"

M2C_UNK func_00131DF0();
f32 func_002B7BA0();
extern s32 D_0042849C;
extern f32 D_00428498;

s32 func_002AC5C0(void *arg0)
{
  f32 temp_f0;
  func_00131DF0();
  temp_f0 = D_00428498 + (((f32) D_0042849C) * func_002B7BA0());
  D_00428498 = temp_f0;
  if (temp_f0 < 0.0f)
  {
    D_00428498 = (temp_f0 = 0.0f);
    D_00428498 = temp_f0;
    *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
    return 1;
  }
  return 3;
}
