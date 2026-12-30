#include "m2c_prelude.h"

extern u8 D_0051E750[];

void func_00211470(s32 arg0, s32 arg1)
{
  u8 *temp_a2;
  temp_a2 = D_0051E750 + (arg0 * 0x2140);
  if (arg1 != 0)
  {
    *((s32 *) (((s8 *) temp_a2) + 0x20EC)) = (s32) ((*((s32 *) (((s8 *) temp_a2) + 0x20EC))) & (~0x10));
  }
  else
  {
    *((s32 *) (((s8 *) temp_a2) + 0x20EC)) = (s32) ((*((s32 *) (((s8 *) temp_a2) + 0x20EC))) | 0x10);
  }
}
