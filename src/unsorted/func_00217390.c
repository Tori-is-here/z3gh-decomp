#include "m2c_prelude.h"

M2C_UNK func_0020EFC0();
extern u8 *D_0051E650[];
extern M2C_UNK D_0051E6D0[];

void func_00217390(void)
{
  int new_var;
  u8 *var_s0;
  var_s0 = D_0051E650[0];
  if (var_s0 != (&(*D_0051E6D0)))
  {
    do
    {
      if (*((s32 *) (((s8 *) var_s0) + 0x8)) == -1)
      {
        func_0020EFC0(var_s0);
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0x0));
    }
    while (new_var = var_s0 != (&(*D_0051E6D0)));
  }
}
