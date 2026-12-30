#include "m2c_prelude.h"

extern s32 D_00427904;
extern s8 D_00432240[];
extern s8 D_00432940[];

void func_0012F5E0(s32 arg0, s32 arg1, s8 *arg2)
{
  s8 *a3 = arg0 + (D_00432240 + (arg1 << 6));
  s32 *a1 = (s32 *)((arg0 * 4) + (D_00432940 + (arg1 << 8)));
  s32 g = D_00427904;
  s8 c;
  while ((c = *arg2++) != 0) {
    *a3++ = c;
    *a1++ = g;
  }
}
