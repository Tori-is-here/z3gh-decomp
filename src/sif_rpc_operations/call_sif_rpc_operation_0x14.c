#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern s32 D_00427FA0;
extern M2C_UNK D_004363C0[];

s32 call_sif_rpc_operation_0x14(s32 arg0)
{
  s32 sp2C;
  sp2C = arg0;
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_004363C0)) != 0);
  memcpy_001256A0(D_00427FA0, &sp2C, 4);
  return -(sceSifCallRpc(&(*D_004363C0), 0x14, 3, D_00427FA0, 4, 0, 0, 0, 0) < 0);
}
