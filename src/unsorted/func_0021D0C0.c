#include "m2c_prelude.h"

M2C_UNK func_0020FA70();
extern M2C_UNK D_00421A44[];

void func_0021D0C0(void *arg0)
{
  s32 sp20[4];
  s8 *new_var;
  new_var = (s8 *) arg0;
  func_0020FA70(&sp20);
  *((s16 *) (new_var + 0x16)) = 2;
  *((s16 *) (new_var + 0x14)) = 0;
  ((void (*)(void *))(*(void **)D_00421A44))(arg0);
  *((M2C_UNK **) (new_var + 4)) = &sp20;
  *((s16 *) (new_var + 0x16)) = 1;
  *((s16 *) (new_var + 0x14)) = 0;
}
