#include "m2c_prelude.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 sceSifCheckStatRpc(void *);
extern s32 *D_00427FA0;
extern u8 D_004363C0[];

s32 func_00145150(s32 arg0, s32 arg1, s32 arg2)
{
  while (sceSifCheckStatRpc(D_004363C0) != 0)
  {
  }
  {
    s32 *p = D_00427FA0;
    p[0] = arg0;
    p[1] = arg1;
    p[2] = arg2;
  }
  return -(sceSifCallRpc(D_004363C0, 8, 3, D_00427FA0, 0x10, 0, 0, 0, 0) < 0);
}
