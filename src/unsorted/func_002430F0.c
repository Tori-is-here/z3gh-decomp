#include "m2c_prelude.h"

s32 func_0021E790();
M2C_UNK func_0023EF70();
M2C_UNK func_0023F560();
extern void *g_render_data_base;

void func_002430F0(void)
{
  unsigned long new_var;
  s32 var_s0;
  if (func_0021E790(0x200000) != 0)
  {
    var_s0 = 0;
    if (0 < (*((s32 *) (((s8 *) g_render_data_base) + 0x8918))))
    {
      do
      {
        func_0023F560(var_s0);
        var_s0 += 1;
      }
      while (var_s0 < (*((s32 *) (((s8 *) g_render_data_base) + (0x8918 & 0xFFFFFFFFFFFFFFFFu)))));
    }
    func_0023EF70();
  }
}
