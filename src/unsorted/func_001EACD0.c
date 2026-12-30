#include "m2c_prelude.h"

M2C_UNK func_0012F650();
s32 strlen_001284F0();
extern M2C_UNK D_00420CB8[];

void func_001EACD0(void)
{
  M2C_UNK *new_var;
  new_var = D_00420CB8;
  func_0012F650(((u32) (0x40 - strlen_001284F0(&(*new_var)))) >> 1, 0xA, new_var = &(*new_var));
}
