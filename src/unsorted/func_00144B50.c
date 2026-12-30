#include "m2c_prelude.h"

M2C_UNK memcpy_001256A0();
s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern s32 D_00427FA0;
extern s32 D_00427FA4;
extern s32 D_00427FA8;
extern s32 D_00427FAC;
extern s32 D_00427FB0;
extern s32 D_00427FB4;
extern s32 D_00427FB8;
extern volatile s32 D_004362C0[];
extern M2C_UNK D_004363C0[];
extern s32 D_004363F0[];
extern s32 D_004363F4[];
extern s32 D_004363F8[];
extern s32 D_004363FC[];

s32 func_00144B50(u8 *arg0)
{
  if (D_00427FA8 != 0)
  {
    return -2;
  }
  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_004363C0)) != 0);
  memcpy_001256A0(D_00427FA0, arg0, 0x10);
  if (sceSifCallRpc(&(*D_004363C0), 4, 0, D_00427FA0, 0x10, D_004362C0, 0x10U, 0, 0) < 0)
  {
    return -1;
  }
  if ((*D_004362C0) == (-1))
  {
    return -2;
  }
  *((s32 *) (((s16 *) arg0) + 0x6)) = *D_004362C0;
  *D_004363F0 = *((s32 *) (((s8 *) arg0) + 0));
  *D_004363F4 = *((s32 *) (((s8 *) arg0) + 4));
  *D_004363F8 = *((s32 *) (((s8 *) arg0) + 8));
  *D_004363FC = *((s32 *) (((s8 *) arg0) + 0xC));
  D_00427FA8 = 1;
  D_00427FAC = 0;
  D_00427FB4 = *((s32 *) (((s8 *) arg0) + 8));
  D_00427FB8 = *((s32 *) (((s8 *) arg0) + 0xC));
  D_00427FB0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00427FA4 = 0;
  return 0;
}
