#include "m2c_prelude.h"

u8 *func_0024B2F0(s32, s32);
s32 strncmp_001287D8(void *, void *, s32);
extern char D_00422408[];
extern s32 *D_00427A60;

void func_0024D300(void)
{
  s32 i;
  u8 *v;
  u8 *s;
  for (i = 0; i < 2; i++)
  {
    D_00427A60[i] = 0;
    v = func_0024B2F0(i, -1);
    s = *(u8 **)(v + *(s32 *)(v + 0xC) * 4 + 0x20);
    if (strncmp_001287D8(s, D_00422408, 4) == 0)
    {
      D_00427A60[i] = (s32)(s + *(s32 *)(s + 0xC));
      D_00427A60[i + 2] = *(s32 *)(s + 8);
    }
  }
}
