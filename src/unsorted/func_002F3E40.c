#include "m2c_prelude.h"

s32 func_002582D0(s32 a, s32 b);
extern s32 D_0057E800[];

void func_002F3E40(s16 *arg0, s16 *arg1)
{
  s32 i;
  s32 r;
  for (i = 0; i < 16; i++)
  {
    r = func_002582D0(arg0[i], arg1[i]);
    D_0057E800[i + 4] = r;
    if (r == -1)
      break;
  }
}
