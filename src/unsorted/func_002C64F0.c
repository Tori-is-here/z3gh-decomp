#include "m2c_prelude.h"

extern void *D_00427A54;

void func_002C64F0(void *arg0)
{
  s32 temp_a0;
  s32 var_v1;
  s8 *new_var;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x14));
  new_var = (s8 *) D_00427A54;
  switch (temp_a0)
  {
    case 0:
      var_v1 = (*((s32 *) (new_var + 0x2C))) | 2;
      *((s32 *) (new_var + 0x2C)) = var_v1;
      break;
    case 1:
      var_v1 = (*((s32 *) (new_var + 0x2C))) & (~2);
      *((s32 *) (new_var + 0x2C)) = var_v1;
      break;
  }
}
