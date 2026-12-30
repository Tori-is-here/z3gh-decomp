#include "m2c_prelude.h"

M2C_UNK func_002178D0();
M2C_UNK func_00248640();
extern void *D_004279D0;
extern void *D_00427A5C;
extern void *g_render_data_base;

void func_002497C0(void)
{
  unsigned int var_v0;
  if ((*((s8 *) (((s8 *) g_render_data_base) + 0x89B5))) != 1)
  {
    if ((*((s32 *) (((s8 *) D_004279D0) + 0x7C))) != 0)
    {
      func_002178D0(2);
    }
    if ((*((s32 *) (((s8 *) D_004279D0) + 0x98))) != 0)
    {
      func_002178D0(0x400);
    }
    if ((*((s32 *) (((s8 *) D_004279D0) + 0x9C))) != 0)
    {
      if (g_render_data_base != ((void *) 0))
      {
        var_v0 = *((s16 *) (((s8 *) g_render_data_base) + 0x8984));
      }
      else
      {
        var_v0 = 0;
      }
      if (var_v0 != 0)
      {
        if ((*((s16 *) (((s8 *) D_00427A5C) + 0x91A))) != 0)
        {
          func_002178D0(0x800);
        }
      }
      else
      {
        *((s16 *) (((s8 *) D_00427A5C) + 0x91A)) = 0;
        func_002178D0(0x800);
      }
    }
    func_00248640();
  }
}
