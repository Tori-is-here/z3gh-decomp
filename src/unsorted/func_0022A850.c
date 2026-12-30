#include "m2c_prelude.h"

void * func_0021EA70();
void * func_0021EC40();
void * func_0021EC70();

void func_0022A850(void *arg0)
{
  void *temp_s0;
  void *temp_s1;
  s32 new_var;
  void *temp_v0;
  temp_s0 = func_0021EC70(*((s32 *) (((s8 *) arg0) + 0)));
  temp_s1 = temp_s0;
  temp_s0 = func_0021EA70(*((s32 *) (((s8 *) arg0) + 0)));
  temp_v0 = func_0021EC40(*((s32 *) (((s8 *) arg0) + 0)));
  *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0))) | 0x10);
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = (s32) (*((s16 *) (((s8 *) temp_s0) + 2)));
  *((s16 *) (((s8 *) temp_s1) + 2)) = (s16) (new_var = *((s32 *) (((s8 *) arg0) + 4)));
}
