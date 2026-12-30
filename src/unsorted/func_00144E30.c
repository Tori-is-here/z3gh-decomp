#include "m2c_prelude.h"

s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern u8 *D_00427FA0;
extern M2C_UNK D_004363C0[];

s32 func_00144E30(s32 arg0, s32 arg1)
{
  u8 *temp_s0;
  temp_s0 = D_00427FA0;
  if (arg1 == arg0)
  {
    return 0;
  }
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_004363C0)) != 0);
  *((s32 *) (((s8 *) temp_s0) + 0)) = arg1;
  *((s32 *) (((s8 *) temp_s0) + 4)) = arg0;
  return -(sceSifCallRpc(&(*D_004363C0), 0x1B, 3, D_00427FA0, 0x10, 0, 0, 0, 0) < 0);
}
