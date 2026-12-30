#include "m2c_prelude.h"

void func_0020B650(s32);
void func_00244A70();
extern u8 D_00409490[];
extern u8 *D_00427A54;

void func_00244E20(int arg0)
{
  f32 f;
  u8 *a2;
  u8 *a1;
  func_00244A70();
  a2 = D_00427A54 + arg0 * 128;
  a1 = D_00409490 + arg0 * 0xC0;
  if (*(s8 *)(a2 + 0x3D) != -1)
  {
    f = *(f32 *)(a2 + 0x24);
    if (!(f < 0.0f))
      *(f32 *)(a1 + 0x60) = 0.1f * f;
    else
      *(f32 *)(a1 + 0x60) = 0.0f;
    func_0020B650(*(s32 *)(a2 + 0x48));
  }
}
