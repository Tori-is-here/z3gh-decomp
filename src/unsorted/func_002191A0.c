#include "m2c_prelude.h"

M2C_UNK func_0020B530();
extern u8 func_00218430[];
extern void *D_00428160;

void func_002191A0(void)
{
  s32 var_v1;
  if (D_00428160 != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00428160) + 0x892C));
  }
  else
  {
    var_v1 = 0;
  }
  if ((var_v1 == 0) && func_00218430)
  {
    func_0020B530(0x04000002, 1);
  }
}
