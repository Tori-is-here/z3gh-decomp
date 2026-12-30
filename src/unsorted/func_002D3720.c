#include "m2c_prelude.h"

extern u8 *g_render_data_base;
extern u8 *D_004284E8;

s32 func_002D3720(void)
{
  s8 *new_var;
  u8 *temp_a0;
  u8 *temp_a1;
  temp_a0 = *((u8 **) (((s8 *) D_004284E8) + 0));
  temp_a1 = D_004284E8 + 0x20;
  new_var = ((s8 *) D_004284E8) + 0x20;
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) D_004284E8) + 0)))) + 0xCAC))) == 2)
  {
    *((f32 *) (((s8 *) D_004284E8) + 0x20)) = (f32) ((*((f32 *) new_var)) + (*((f32 *) (((s8 *) g_render_data_base) + 0x8930))));
  }
  if ((*((s16 *) (((s8 *) temp_a0) + 0xCAC))) == 3)
  {
    *((f32 *) (((s8 *) temp_a1) + 4)) = (f32) ((*((f32 *) (((s8 *) temp_a1) + 4))) + (*((f32 *) (((s8 *) g_render_data_base) + 0x8930))));
  }
  if ((!((*((f32 *) new_var)) < 60.0f)) && (!((*((f32 *) (((s8 *) temp_a1) + 4))) < 60.0f)))
  {
    return 1;
  }
  return 0;
}
