
#include "m2c_prelude.h"

extern f32 D_00427C2C;
extern f32 D_0042803C;
extern u8 *D_0042839C;
extern void func_00275860();
extern void func_00275DE0();

void func_00275D60(u8 *arg0)
{
  M2C_UNK *var_v1;
  M2C_UNK *var_v1_2;
  s32 temp_v1;
  u8 *temp_t0;
  temp_v1 = (*((s32 *) (((s8 *) arg0) + 0x30))) + 1;
  *((s32 *) (((s8 *) arg0) + 0x30)) = temp_v1;
  temp_t0 = arg0 + 0x30;
  if (!((((f32) (temp_v1 + 1)) * D_0042803C) < D_00427C2C))
  {
    *((s32 *) (((s8 *) D_0042839C) + 0x4C)) = (s32) ((*((s32 *) (((s8 *) D_0042839C) + 0x4C))) + (*((s32 *) (((s8 *) temp_t0) + 4))));
    *((s32 *) (((s8 *) temp_t0) + 4)) = 0;
    if ((&func_00275DE0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    else
    {
      var_v1 = &func_00275DE0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
    temp_t0 = *((u8 **) (((s8 *) D_0042839C) + 0x1C));
    if ((&func_00275860) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &func_00275860;
    }
    *((M2C_UNK **) (((s8 *) temp_t0) + 0x1C)) = var_v1_2;
  }
}
