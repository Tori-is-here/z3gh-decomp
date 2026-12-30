#include "m2c_prelude.h"

void * func_0021EC40();

void func_0022A630(s32 *arg0)
{
  s16 temp_a0;
  s8 *new_var;
  void *temp_v0;
  temp_v0 = func_0021EC40(*arg0);
  *((s16 *) (((s8 *) temp_v0) + 0x5C)) = (s16) ((*((s16 *) (((s8 *) temp_v0) + 0x5C))) + 1);
  temp_a0 = *((s16 *) (((s8 *) temp_v0) + 0x5C));
  new_var = (s8 *) temp_v0;
  if ((*((s16 *) (new_var + 0x5E))) < temp_a0)
  {
    *((s16 *) (new_var + 0x5E)) = temp_a0;
  }
}
