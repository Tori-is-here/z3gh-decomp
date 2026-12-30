#include "m2c_prelude.h"

void memcpy_001256A0(void *, s32, s32);
s32 sceSifCallRpc();
s32 sceSifCheckStatRpc(void *);
extern void *D_00427FA0;
extern M2C_UNK D_004363C0[];

s32 func_00144AC0(s32 arg0)
{
  while (sceSifCheckStatRpc(D_004363C0) != 0)
  {
  }
  memcpy_001256A0(D_00427FA0, arg0, 0x40);
  return -(sceSifCallRpc(D_004363C0, 3, 3, D_00427FA0, 0x40, 0, 0, 0, 0) < 0);
}
