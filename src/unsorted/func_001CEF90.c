#include "m2c_prelude.h"

extern s32 g_render_data_base;
extern M2C_UNK D_00496120[];

s32 func_001CEF90(void *arg0, void *arg1)
{
  s32 temp_a2;
  s32 new_var2[2];
  u8 *temp_v0;
  u8 *temp_v1;
  u8 *temp_v1_2;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_a2 = *((s32 *) (((s8 *) temp_v1) + 0));
  new_var2[0] = (*((s32 *) (((s8 *) temp_v1) + 4))) * 4;
  new_var2[1] = g_render_data_base;
  temp_v1_2 = *((u8 **) (((s8 *) (new_var2[0] + new_var2[1])) + 0x8974));
  temp_v1 = D_00496120;
  *((s16 *) (((s8 *) temp_v1_2) + 0x1FEA)) = (s16) temp_a2;
  {
    u32 entry_index = *(u8 *)(temp_v1 + temp_a2 * 0x28 + 0x15);
    temp_v0 = (u8 *)(entry_index + (u32)temp_v1_2);
  }
  new_var2[1] = *((s8 *) (((s8 *) temp_v0) + 0x1FBD));
  if (new_var2[1] < 4)
  {
    *((s8 *) (((s8 *) temp_v0) + 0x1FBD)) = (s8) (new_var2[1] + 1);
  }
  return 1;
}
