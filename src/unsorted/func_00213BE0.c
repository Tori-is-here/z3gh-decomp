#include "m2c_prelude.h"

typedef struct { u8 d[8512]; } S8512;
extern S8512 D_0051E750[];
M2C_UNK func_0020E230();

void func_00213BE0(void *arg0)
{
  func_0020E230(&D_0051E750[*(s16 *)((s8 *)arg0 + 0x66)], 1);
}
