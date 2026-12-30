#include "m2c_prelude.h"

M2C_UNK func_002967D0();
extern u8 *D_0055ECC4[];

void func_0029F110(void)
{
  s32 var_s1;
  u8 *var_s0;
  var_s1 = 0;
  var_s0 = D_0055ECC4[0] + 0x80;
  do
  {
    func_002967D0(var_s0);
    var_s1 += 1;
    *(s32 *) var_s0 = -1;
    var_s0 += 0x40;
  }
  while (var_s1 < 0x40);
}
