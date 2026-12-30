#include "m2c_prelude.h"
s32 strlen_001284F0();
s32 strncmp_001287D8();
extern u8 D_003A6AC0[];
s32 dispatch_registered_resource_format(u8 *arg0)
{
  u8 *new_var;
  void (*var_s1)(u8 *);
  s32 var_s0;
  u8 *temp_s4;
  new_var = arg0;
  new_var = (u8 *) (((u32) new_var) + 0);
  new_var = (u8 *) (((u32) new_var) + 1);
  var_s1 = 0;
  var_s0 = 0;
  while (*((s32 *) (D_003A6AC0 + (((u32) var_s0) * 8))))
  {
    temp_s4 = (D_003A6AC0 + (var_s0 * 8)) + 4;
    if (strncmp_001287D8(temp_s4, new_var, strlen_001284F0(temp_s4)) == 0)
    {
      var_s1 = *((void (**)(u8 *)) (D_003A6AC0 + (((u32) var_s0) << 3)));
      break;
    }
    var_s0++;
  }

  if ((*arg0) == 0x21)
  {
    return 0;
  }
  var_s1(arg0);
  *arg0 = 0x21;
  return 1;
}
