#include "m2c_prelude.h"

extern u8 *D_0042847C;

void func_002A7180(s32 arg0, s32 arg1, s32 arg2)
{
  s32 *new_var;
  new_var = (s32 *) ((*((s32 *) (((s8 *) D_0042847C) + 0x4C))) + (arg0 * 4));
  *((s32 *) ((*new_var) + (arg1 << 5))) = arg2;
}
