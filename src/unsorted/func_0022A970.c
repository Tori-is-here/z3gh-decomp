#include "m2c_prelude.h"

void * func_0021EC40();
M2C_UNK func_0023E5B0();

void func_0022A970(void *arg0)
{
  s8 *new_var;
  s8 *new_var2;
  s32 temp_a0;
  void *temp_v0;
  temp_v0 = func_0021EC40(*((s32 *) (((s8 *) arg0) + 0)));
  *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0))) | 1);
  new_var = (s8 *) arg0;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = (s32) (*((s32 *) (new_var + 4)));
  func_0023E5B0(*((s32 *) (new_var + 0)), *((s32 *) (new_var + 4)));
  new_var2 = (s8 *) temp_v0;
  temp_a0 = *((s32 *) (new_var + 4));
  if ((*((s16 *) (((s8 *) temp_v0) + 0x50))) < temp_a0)
  {
    *((s16 *) (new_var2 + 0x50)) = (s16) temp_a0;
  }
}
