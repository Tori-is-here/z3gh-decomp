#include "m2c_prelude.h"

M2C_UNK func_0020E0C0();
M2C_UNK func_0020E410();
extern void *g_render_data_base;
extern s8 D_0051E750[];

void func_002110D0(s32 arg0)
{
  void *temp_a0;
  if ((*((s8 *) (((s8 *) g_render_data_base) + 0x89B5))) != 1)
  {
    temp_a0 = D_0051E750 + (arg0 * 0x2140);
    if ((*((s32 *) (((s8 *) temp_a0) + 0x94))) != 0)
    {
      func_0020E410(temp_a0, arg0 * 0x84);
      func_0020E0C0();
    }
  }
}
