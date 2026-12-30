#include "m2c_prelude.h"

extern void *D_00428160;

s32 func_001B27B0(void)
{
  s8 *new_var;
  if (D_00428160 == ((void *) 0))
  {
    return 0;
  }
  new_var = (s8 *) D_00428160;
  *((s32 *) (new_var + 0x8954)) = 0;
  *((s8 *) (new_var + 0x8AED)) = 1;
  *((s8 *) (new_var + 0x8AEE)) = 0;
  return 0;
}
