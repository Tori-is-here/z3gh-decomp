#include "m2c_prelude.h"

M2C_UNK func_0020CE20();
M2C_UNK func_0020EFC0();
M2C_UNK func_00211A40();
M2C_UNK func_0021A700();
M2C_UNK func_00248400();
M2C_UNK func_0024BA60();
extern u8 *D_0051E650[];
extern M2C_UNK D_0051E6D0[];

void func_00217F20(void)
{
  s32 temp_v0;
  u8 *var_s0;
  u8 *var_s0_2;
  var_s0 = D_0051E650[0];
  if (var_s0 != (&(*D_0051E6D0)))
  {
    do
    {
      if ((((u64) (((s64) (*((s16 *) (((s8 *) var_s0) + 0x1E)))) << 0x20)) >> 0x20) != 0)
      {
        *((s32 *) (((s8 *) var_s0) + 8)) = -1;
        temp_v0 = *((s32 *) (((s8 *) var_s0) + 0xC));
        if (temp_v0 > 0)
        {
          ((M2C_UNK (*)(u8 *)) temp_v0)(var_s0);
        }
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0));
    }
    while (var_s0 != (&(*D_0051E6D0)));
  }
  var_s0_2 = D_0051E650[0];
  if (var_s0_2 != (&(*D_0051E6D0)))
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0_2) + 8))) == (-1))
      {
        func_0020EFC0(var_s0_2);
      }
      var_s0_2 = *((u8 **) (((s8 *) var_s0_2) + 0));
    }
    while (var_s0_2 != (&(*D_0051E6D0)));
  }
  func_00211A40(-1);
  func_0020CE20(-1);
  func_0021A700();
  func_00248400();
  func_0024BA60();
}
