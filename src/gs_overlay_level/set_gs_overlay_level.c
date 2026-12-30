#include "m2c_prelude.h"

void rebuild_gs_overlay_packet_layout(void);
extern M2C_UNK D_00412680[];
extern volatile f32 D_00428050;
extern s32 D_00428054;
extern s8 D_0042807C;
extern s8 D_00428080;
extern volatile s32 D_00428098;
extern u32 D_004280A4;

void set_gs_overlay_level(f32 level)
{
  f32 old;
  u8 *p;
  u16 a;
  u16 b;
  u16 c;
  u16 d;
  s32 value;
  s32 inverse;
  int new_var;
  u32 count;
  old = D_00428050;
  if (old != level)
  {
    D_00428050 = level;
    D_00428054 = (s32) (8.0f * (1.0f - D_00428050));
    if ((old != 0.0f) ^ (level != 0.0f))
    {
      rebuild_gs_overlay_packet_layout();
      return;
    }
    if ((D_0042807C == 0) || (D_00428080 == 0))
    {
      p = (u8 *) (((u32) D_00412680) | 0x20000000);
      value = D_00428054;
      inverse = 16 - value;
      p += 0xB0;
      a = value;
      new_var = D_00428098 * 16;
      b = new_var + ((0, value));
      c = inverse;
      new_var = D_00428098 * 16;
      d = new_var + inverse;
      count = D_004280A4 >> 6;
      while (count != 0)
      {
        *((u16 *) (p + 0x12)) = a;
        *((u16 *) (p + 0x32)) = b;
        *((u16 *) (p + 0x72)) = c;
        *((u16 *) (p + 0x92)) = d;
        count--;
        p += 0xC0;
      }

    }
  }
}
