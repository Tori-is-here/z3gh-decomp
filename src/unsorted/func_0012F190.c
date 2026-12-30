#include "m2c_prelude.h"

extern f32 D_003A7140[0x4000];

f32 func_0012F190(s32 arg0)
{
  f32 var_f0;
  s32 var_a1;
  int new_var;
  new_var = ((s32) (&D_003A7140)) | 0x20000000;
  var_a1 = arg0 & 0x3FFF;
  if (!(arg0 & 0x4000))
  {
    var_a1 = 0x4000 - var_a1;
  }
  var_f0 = *((f32 *) (new_var + (var_a1 * 4)));
  if ((arg0 + 0x4000) & 0x8000)
  {
    var_f0 = -var_f0;
  }
  return var_f0;
}
