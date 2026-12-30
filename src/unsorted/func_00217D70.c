#include "m2c_prelude.h"

M2C_UNK func_0020CE20();
M2C_UNK func_0020EFC0();
M2C_UNK func_0021A570();
M2C_UNK memset_00125858();
extern u8 *D_0051E650[0x40];
extern M2C_UNK D_0051E6D0[];

void func_00217D70(s64 arg0)
{
  s8 *new_var;
  u8 sp30[0x2C];
  s32 temp_v0;
  s64 new_var3;
  s64 temp_s0;
  short new_var2;
  u8 *var_s0;
  u8 *var_s1;
  var_s1 = D_0051E650[0];
  if (var_s1 != (&(*D_0051E6D0)))
  {
    temp_s0 = (s16)arg0;
    do
    {
      if (((temp_s0 == (-1)) || ((new_var2 = *((s16 *) (((s8 *) var_s1) + 0x1C))) == (new_var3 = temp_s0))) && ((*((s16 *) (((s8 *) var_s1) + 0x1E))) & (~0x800)))
      {
        new_var = (s8 *) var_s1;
        *((s32 *) (new_var + 8)) = -1;
        temp_v0 = *((s32 *) (new_var + 0xC));
        if (temp_v0 > 0)
        {
          ((M2C_UNK (*)(u8 *)) temp_v0)(var_s1);
        }
      }
      var_s1 = *((u8 **) (((s8 *) var_s1) + 0));
    }
    while (var_s1 != (&(*D_0051E6D0)));
  }
  var_s0 = D_0051E650[0];
  if (var_s0 != (&(*D_0051E6D0)))
  {
    do
    {
      if ((*((s32 *) (((s8 *) var_s0) + 8))) == (-1))
      {
        func_0020EFC0(var_s0);
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0));
    }
    while (var_s0 != (&(*D_0051E6D0)));
  }
  memset_00125858(sp30, 0, 0x2C);
  func_0021A570(0x10, sp30);
  func_0020CE20(-1);
}
