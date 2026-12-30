#include "m2c_prelude.h"

s32 func_00296C50();
extern s32 D_0055ECC4[];

void func_0029EC30(s32 arg0, s32 arg1)
{
  u32 temp_v0;
  s32 new_var;
  temp_v0 = func_00296C50(arg0);
  if (temp_v0 != (-1))
  {
    *((s32 *) (((s8 *) ((temp_v0 * 4) + ((0, new_var = *D_0055ECC4)))) + 0x11A0)) = arg1;
  }
}
