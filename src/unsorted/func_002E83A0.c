#include "m2c_prelude.h"

void *memcpy_001256A0(void *dst, void *src, u32 n);
extern u8 D_0040FD60[];
extern void *g_mode_reset_word_00428500;
extern u8 D_0046A5B0[];

void func_002E83A0(void)
{
  void *g = g_mode_reset_word_00428500;
  s32 i;
  for (i = 0; i < 2; i++)
  {
    s8 *d = (s8 *)(D_0046A5B0 + 0x2BAD2 + i * 10);
    s8 *s = (s8 *)(D_0046A5B0 + 0x2BAEE + i * 10);
    s8 c;
    d[0] = s[0];
    d[1] = s[1];
    c = d[0];
    if (c == 0 || c == 1)
    {
      memcpy_001256A0(d + 2, D_0040FD60 + c * 8, 8);
    }
    else
    {
      d[2] = s[2];
      d[3] = s[3];
      d[4] = s[4];
      d[5] = s[5];
      d[6] = s[6];
      d[7] = s[7];
      d[8] = s[8];
      d[9] = s[9];
    }
  }
  *(s32 *)((s8 *)g + 0x35C) = 0;
  *(s32 *)((s8 *)g + 0x360) = 0;
  *(s32 *)((s8 *)g + 0x364) = 0;
  *(s32 *)((s8 *)g + 0x358) = 0x42700000;
}
