#include "m2c_prelude.h"

void *memcpy_001256A0(void *, void *, s32);
extern u32 D_004284F0;
extern s32 D_004284F4;
extern f32 D_0044AAA0[];
extern f32 D_0044AAE0[];
extern u8 D_0044ABA0[];
extern u8 D_005767F0[];
extern u8 D_005787F0[];
extern f32 D_00578808[];
extern f32 D_0057880C[];

void apply_effect_template_mask_to_current_block(void)
{
  s32 i;
  s32 off;
  u8 *p2;
  f32 *p1;
  f32 *p0;
  i = 0;
  off = 0;
  p2 = D_0044ABA0;
  p1 = D_0044AAA0;
  p0 = D_0044AAE0;
  do
  {
    if ((D_004284F0 >> i) & 1)
    {
      memcpy_001256A0(off + (D_005767F0 + (D_004284F4 << 9)), D_005787F0, 0x20);
      memcpy_001256A0(p2, D_005787F0, 0x10);
      *p1 = *D_00578808;
      *p0 = *D_0057880C;
    }
    i++;
    off += 0x20;
    p2 += 0x10;
    p1++;
    p0++;
  }
  while (i < 0x10);
}
