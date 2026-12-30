#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
s32 sceSifCallRpc(void *, s32, s32, s32, s32, volatile s32 *, s32, void *, void *);
s32 sceSifCheckStatRpc();
extern s32 D_00427FA0;
extern volatile u32 D_00427FA4;
extern volatile s32 D_00427FA8;
extern s32 D_00427FAC;
extern s32 D_00427FB0;
extern s32 D_00427FB4;
extern s32 D_00427FB8;
extern volatile s32 D_004362C0[];
extern M2C_UNK D_004363C0[];
extern s32 D_00436400[];
extern s32 D_00436404[];
extern s32 D_00436408[];
extern s32 D_0043640C[];

s32 func_00144EF0(s32 *arg0)
{
  if (D_00427FA8 != 0)
  {
    return -2;
  }
  do
  {
  }
  while (sceSifCheckStatRpc(D_004363C0) != 0);
  memcpy_001256A0(D_00427FA0, arg0, 0x10);
  if (sceSifCallRpc(D_004363C0, 0x11, 0, D_00427FA0, 0x10, D_004362C0, 0x10, 0, 0) < 0)
  {
    return -1;
  }
  if ((*D_004362C0) == (-1))
  {
    return -2;
  }
  arg0[3] = *D_004362C0;
  *D_00436400 = arg0[0];
  *D_00436404 = arg0[1];
  *D_00436408 = arg0[2];
  *D_0043640C = arg0[3];
  {
    s32 active = 1;
    D_00427FA8 = active;
    D_00427FAC = 0;
    D_00427FB4 = arg0[2];
    D_00427FB8 = arg0[3];
    D_00427FB0 = arg0[1];
  }
  D_00427FA4 = 1;
  return 0;
}
