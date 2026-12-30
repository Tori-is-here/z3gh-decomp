#include "m2c_prelude.h"

M2C_UNK func_002F5A00();
extern void *g_render_data_base;
extern void *D_004284E8;

void func_002D4AB0(void)
{
  void *new_var;
  void *new_var3;
  s8 *new_var2;
  new_var3 = D_004284E8;
  new_var = g_render_data_base;
  new_var2 = (s8 *) new_var3;
  if (new_var3 != ((void *) 0))
  {
    *((void **) (new_var2 + 0)) = (void *) (((u8 *) new_var) + 0x830);
    *((s32 *) (new_var2 + 4)) = (s32) (*((s8 *) (((s8 *) new_var) + 0x8AF6)));
    *((s32 *) (new_var2 + 8)) = -1;
    func_002F5A00(new_var3, new_var);
  }
}
