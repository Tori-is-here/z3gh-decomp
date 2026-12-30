#include "m2c_prelude.h"

extern M2C_UNK func_001D0980[];
extern u8 *g_render_data_base;

s32 func_001D09D0(u8 *arg0, u8 *arg1)
{
  s8 *new_var;
  new_var = (s8 *) g_render_data_base;
  *((s32 *) (((s8 *) arg0) + 0x24)) = (s32) (*(*((s32 **) (((s8 *) arg1) + 0x2C))));
  *((f32 *) (((s8 *) arg0) + 0x2C)) = (f32) (*((f32 *) (new_var + 0x8954)));
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &(*func_001D0980);
  return 3;
}
