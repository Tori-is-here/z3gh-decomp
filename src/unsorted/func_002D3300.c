#include "m2c_prelude.h"

extern void *D_004284E8;

s32 func_002D3300(void)
{
  s8 *new_var;
  new_var = ((s8 *) D_004284E8) + 0x20;
  if ((*((s16 *) (((s8 *) D_004284E8) + 0x32))) == 0x1A)
  {
    *((s32 *) new_var) = (*((s32 *) new_var)) + 1;
  }
  if ((*((s32 *) new_var)) >= 3)
  {
    return 1;
  }
  return 0;
}
