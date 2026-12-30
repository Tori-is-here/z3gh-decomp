#include "m2c_prelude.h"

M2C_UNK func_001D9C50();
extern s32 g_render_data_base;

s32 func_001CE330(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  func_001D9C50(*((s32 *) (((s8 *) (new_var + g_render_data_base)) + 0x8974)), 0);
  return 1;
}
