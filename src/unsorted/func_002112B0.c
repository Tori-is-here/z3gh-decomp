#include "m2c_prelude.h"
extern void func_0020E230(void *);
extern u8 D_0051E750[];
void func_002112B0(s32 arg0)
{
  int new_var;
  new_var = arg0 << 5;
  new_var = (new_var + arg0) << 2;
  func_0020E230((void *) (((u8 *) D_0051E750) + ((new_var + arg0) * 64)));
}
