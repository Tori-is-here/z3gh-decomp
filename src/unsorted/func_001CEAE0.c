#include "m2c_prelude.h"

extern s32 D_00428160;

s32 func_001CEAE0(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (new_var + D_00428160)) + 0x8974)))) + 0x1CFC)));
  return 1;
}
