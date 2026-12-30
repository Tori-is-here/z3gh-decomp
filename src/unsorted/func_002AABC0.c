#include "m2c_prelude.h"

M2C_UNK func_002A7100();
s32 func_002A7DA0();
extern M2C_UNK D_0055FCE0[];

s32 func_002AABC0(s32 **arg0)
{
  s32 var_s0 = 0;
  s32 var_s1 = 0;
  if (0 < func_002A7DA0())
  {
    do
    {
      func_002A7100(*((s32 *) (((s8 *) (var_s0 + ((&(*D_0055FCE0)) + ((*(*arg0)) * 0x3C)))) + 0x10)));
      var_s0 += 0x6;
      var_s1 += 1;
    }
    while (var_s1 < func_002A7DA0());
  }
  return 1;
}
