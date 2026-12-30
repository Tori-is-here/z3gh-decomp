#include "m2c_prelude.h"

M2C_UNK func_0020B650();
M2C_UNK func_00244A70();
extern M2C_UNK D_00409490[];
extern s32 D_00427A54;

void func_00244C10(s32 arg0)
{
  f32 temp_f1;
  unsigned int temp_a3;
  u8 *temp_a1;
  u8 *temp_a2;
  func_00244A70();
  temp_a3 = arg0 << 7;
  temp_a2 = (unsigned char *) (D_00427A54 + temp_a3);
  temp_a1 = &(*D_00409490);
  temp_a1 = (0, temp_a1 + (arg0 * 0xC0));
  if ((*((s8 *) (((s8 *) temp_a2) + 0x3D))) != (-1))
  {
    temp_f1 = *((f32 *) (((s8 *) temp_a2) + 0x24));
    if (!(temp_f1 < 0.0f))
    {
      *((f32 *) (((s8 *) temp_a1) + 0x60)) = (f32) (0.1f * temp_f1);
    }
    else
    {
      *((f32 *) (((s8 *) temp_a1) + 0x60)) = 0.0f;
    }
    func_0020B650(*((s32 *) (((s8 *) temp_a2) + 0x48)), temp_a1, temp_a2, temp_a3);
  }
}
