#include "m2c_prelude.h"

extern s8 D_0051E750[];

void func_002113D0(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_v1;
  u8 *temp_a3;
  temp_a3 = (&(*D_0051E750)) + (arg0 * 0x2140);
  if (arg1 != 0)
  {
    var_v1 = (*((s32 *) (((s8 *) temp_a3) + 0x20EC))) | 0x40;
    *((s32 *) (((s8 *) temp_a3) + 0x20EC)) = var_v1;
  }
  else
  {
    var_v1 = (*((s32 *) (((s8 *) temp_a3) + 0x20EC))) & (~0x40);
    *((s32 *) (((s8 *) temp_a3) + 0x20EC)) = var_v1;
  }
  *((s32 *) (((s8 *) temp_a3) + 0x213C)) = arg2;
}
