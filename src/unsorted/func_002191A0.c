#include "m2c_prelude.h"

M2C_UNK func_0020B530();
extern u8 func_00218430[];
extern void *g_render_data_base;

void func_002191A0(void)
{
  s32 var_v1;
  if (g_render_data_base != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) g_render_data_base) + 0x892C));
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
