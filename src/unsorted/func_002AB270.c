#include "m2c_prelude.h"

M2C_UNK func_002A73D0();

s32 func_002AB270(void *arg0, void *arg1)
{
  s8 *new_var;
  s32 new_var3;
  struct {
    f32 a;
    f32 b;
    s32 c;
    s32 d;
  } sp10;
  void *temp_v1;
  f32 new_var4;
  unsigned int new_var2;
  new_var = ((s8 *) (*((void **) (((s8 *) arg1) + 0x2C)))) + 8;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var2 = *((s32 *) (((s8 *) temp_v1) + 0xC));
  new_var3 = *((s32 *) new_var);
  new_var4 = *((f32 *) (((s8 *) temp_v1) + 0));
  sp10.a = *((f32 *) (((s8 *) temp_v1) + 4));
  sp10.c = 0;
  sp10.d = 0x3F800000;
  sp10.b = new_var4;
  func_002A73D0(new_var2, new_var3, &sp10);
  return 1;
}
