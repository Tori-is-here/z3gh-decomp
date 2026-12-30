#include "m2c_prelude.h"

void memcpy_001256A0(void *, void *, s32);
extern u32 D_004284F0;
extern s32 D_004284F4;
extern f32 D_0044AAA0[];
extern f32 D_0044AAE0[];
extern u8 D_0044ABA0[];
extern u8 D_005767F0[];

void copy_masked_effect_rows_from_block(u8 *arg0)
{
  s32 i;
  u8 *p;
  u8 *dst;
  f32 *a;
  f32 *b;
  if (arg0 == 0)
  {
    arg0 = D_005767F0 + (D_004284F4 << 9);
  }
  p = arg0;
  i = 0;
  dst = D_0044ABA0;
  a = D_0044AAA0;
  b = D_0044AAE0;
  do
  {
    if ((D_004284F0 >> i) & 1)
    {
      memcpy_001256A0(dst, p, 0x10);
      *a = *(f32 *)(p + 0x18);
      *b = *(f32 *)(p + 0x1C);
    }
    i++;
    p += 0x20;
    dst += 0x10;
    a++;
    b++;
  }
  while (i < 0x10);
}
