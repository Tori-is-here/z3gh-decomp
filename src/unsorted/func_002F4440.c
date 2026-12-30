#include "m2c_prelude.h"

extern M2C_UNK func_002F4410[];
extern u8 *g_render_data_base;
extern u8 *D_00428538;

void func_002F4440(void)
{
  u8 *new_var;
  s8 *new_var2;
  new_var = g_render_data_base;
  new_var2 = (s8 *) D_00428538;
  *((s8 *) (((s8 *) new_var) + 0x8AF2)) = 1;
  if (new_var && new_var)
  {
  }
  *((s8 *) (((s8 *) new_var) + 0x8AF3)) = -1;
  *((s32 *) (((s8 *) new_var) + 0x895C)) = 0;
  *((M2C_UNK **) (new_var2 + 0x24)) = &(*func_002F4410);
}
