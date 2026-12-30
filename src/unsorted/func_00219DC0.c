#include "m2c_prelude.h"

M2C_UNK func_0020FA70();
extern M2C_UNK D_004212F0[];
extern M2C_UNK D_004212F4[];

void func_00219DC0(void *arg0)
{
  s8 *new_var;
  M2C_UNK sp20[4];
  func_0020FA70(sp20);
  new_var = (s8 *) arg0;
  *((M2C_UNK **) (new_var + 4)) = sp20;
  *((s16 *) (new_var + 0x20)) = 1;
  *((s16 *) (((s8 *) arg0) + 0x22)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x24)) = 0;
  ((void (*)(void *))(*(void **)D_004212F4))(arg0);
  *((s16 *) (new_var + 0x20)) = 2;
  ((void (*)(void *))(*(void **)D_004212F0))(arg0);
}
