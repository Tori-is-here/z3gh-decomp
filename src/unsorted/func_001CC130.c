#include "m2c_prelude.h"

M2C_UNK func_001EA470(s32 a, s32 b, s32 c, s32 d, float e, float f);

void func_001CC130(u8 *arg0)
{
  int new_var;
  u8 *p = arg0 + 0x3C;
  func_001EA470(*((s32 *) p), *((s32 *) (p + 4)), 0, 0, 0.0f, 1.0f);
}
