#include "m2c_prelude.h"

extern void func_002F30F0(void *, s32, s32);
extern s8 D_0046A5B1[];
extern s8 D_0046A5CC[];
extern s8 D_00495A16[];
extern u16 D_00495B92[];
extern u8 D_00578840[];
extern s16 D_0057E7F4[];

s64 func_00312BC0(s8 *arg0)
{
  s16 index = D_0057E7F4[0];
  s16 slot = arg0[0];
  s64 result = -1;
  u8 *dst;
  if (index != (-1))
  {
    if (index < 1000)
    {
      D_00495A16[index] = 1;
    }
    else
    {
      result = (s16) (index - 1000);
      D_00495B92[0] |= (u16) (1 << result);
    }
  }
  dst = dst + (((s16) slot) * 12);
  dst = (dst = D_00578840);
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x258)) = arg0[4];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x259)) = arg0[5];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25A)) = arg0[6];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25B)) = arg0[7];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25C)) = arg0[8];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25D)) = arg0[9];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25E)) = arg0[10];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25F)) = arg0[11];
  *((s32 *) ((dst + (((s16) slot) * 12)) + 0x260)) = *((s32 *) (arg0 + 12));
  func_002F30F0(dst, D_0046A5B1[0], D_0046A5CC[0]);
  return result;
}
