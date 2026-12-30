#include "m2c_prelude.h"

extern M2C_UNK D_0051E750[];

void func_00211420(s32 arg0, s32 arg1)
{
  s32 var_v1;
  u8 *temp_a2;
  s32 idx = ((arg0 << 5) & 0xFFFFFFFFu) + arg0;
  idx = (idx << 2) + arg0;
  temp_a2 = (&(*D_0051E750)) + (idx << 4);
  if (arg1 != 0)
  {
    var_v1 = (*((s32 *) (((s8 *) temp_a2) + 0x20EC))) | 0x20;
    *((s32 *) (((s8 *) temp_a2) + 0x20EC)) = var_v1;
  }
  else
  {
    var_v1 = (*((s32 *) (((s8 *) temp_a2) + 0x20EC))) & (~0x20);
    *((s32 *) (((s8 *) temp_a2) + 0x20EC)) = var_v1;
  }
}
