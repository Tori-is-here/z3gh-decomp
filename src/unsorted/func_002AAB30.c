#include "m2c_prelude.h"

M2C_UNK func_002A6E80();
M2C_UNK func_002A70E0();
extern u8 D_0055FCE0[];

s32 func_002AAB30(s32 **arg0, void *arg1)
{
  s32 temp_s0;
  void *temp_s1;

  temp_s0 = *M2C_FIELD(arg1, s32 **, 0x2C);
  temp_s1 = D_0055FCE0 + (**arg0 * 0xF0) + (temp_s0 * 0x18);
  func_002A6E80(temp_s0, M2C_FIELD(temp_s1, s32 *, 0x14), (temp_s0 << 8) + 0x850000, 0);
  func_002A70E0(temp_s0, M2C_FIELD(temp_s1, s32 *, 0x10));
  return 1;
}
