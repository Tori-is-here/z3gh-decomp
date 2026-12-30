#include "m2c_prelude.h"

extern u32 D_00427918;
extern u32 D_0042791C;

s32 update_render_state_token_pair(s32 arg0, u32 arg1)
{
  s32 var_a3;
  s32 var_a0;
  u64 var_a2;
  if (arg0 != 1)
  {
    var_a2 = D_00427918;
  }
  else
  {
    var_a2 = D_0042791C;
  }
  var_a0 = arg0 + 1;
  var_a3 = 0;
  goto check;
loop:
  if (var_a0 & 1)
  {
    (&D_00427918)[var_a3] = arg1;
  }
  var_a3 += 1;
  var_a0 = var_a0 >> 1;
check:
  if (var_a3 < 2)
  {
    goto loop;
  }
  return (s32) var_a2;
}
