#include "m2c_prelude.h"

M2C_UNK func_0020FA70();
extern void *D_004212F4[];

void func_002197D0(void *arg0)
{
  M2C_UNK sp20[4];
  func_0020FA70(sp20);
  *((M2C_UNK **) (((s8 *) arg0) + 4)) = sp20;
  *((s16 *) (((s8 *) arg0) + 0x20)) = 22;
  *((s16 *) (((s8 *) arg0) + 0x22)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x24)) = 0;
  ((void (*)(void *))(*(void **)D_004212F4))(arg0);
}
