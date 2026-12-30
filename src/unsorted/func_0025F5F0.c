#include "m2c_prelude.h"

M2C_UNK func_0022AA80();
extern void *g_render_data_base;

s32 func_0025F5F0(void *arg0, void *arg1)
{
  s32 new_var2[3];
  unsigned int new_var;
  new_var2[0] = *((s32 *) (((s8 *) (*((void **) (((s8 *) g_render_data_base) + 0x8974)))) + 0x1350));
  new_var2[1] = (new_var = *(*((s32 **) (((s8 *) arg1) + 0x2C))));
  if (new_var2[1] > 0)
  {
    func_0022AA80(0x31, &new_var2[0]);
  }
  return 1;
}
