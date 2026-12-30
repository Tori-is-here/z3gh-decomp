#include "m2c_prelude.h"

extern s32 D_00427CBC;

void func_002B09D0(s32 arg0)
{
  s32 var_a0;
  int new_var;
  var_a0 = arg0;
  if ((var_a0 < 0) || (var_a0 > (0x1E - 1)))
  {
    var_a0 = 0;
  }
  new_var = var_a0;
  D_00427CBC = new_var + 0x0BB80000;
}
