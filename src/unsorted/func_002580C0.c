#include "m2c_prelude.h"

extern M2C_UNK D_0049612A[];

s64 func_002580C0(s32 arg0)
{
  M2C_UNK *new_var;
  return ((s64) (((((*(new_var = ((u8 *)D_0049612A) + (arg0 * 5) * 8)) & 0xFFu) & 0xFFFFFFFFFFFFFFFF) & 3) << 0x38)) >> 0x38;
}
