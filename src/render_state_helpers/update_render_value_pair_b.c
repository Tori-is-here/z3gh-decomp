#include "m2c_prelude.h"

extern s64 D_003A6BD0[];
extern s64 D_003A6BD8[];

s64 update_render_value_pair_b(s32 arg0, s64 arg1)
{
  s32 var_a3;
  s64 var_v0;
  if (arg0 != 1)
  {
    var_a3 = (var_v0 = *D_003A6BD0);
  }
  else
  {
    var_v0 = *D_003A6BD8;
  }
  arg0 = arg0 + 1;
  var_a3 = 0;
  while (var_a3 < 2)
  {
    ;
    if (arg0 & 1)
    {
      (&(*D_003A6BD0))[var_a3] = arg1;
    }
    var_a3 += 1;
    arg0 = arg0 >> 1;
  }

  return var_v0;
}
