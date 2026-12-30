#include "m2c_prelude.h"

M2C_UNK configure_character_audio_resource_request();
extern s32 g_render_data_base;

s32 func_001CD340(void *arg0, void *arg1)
{
  s32 temp_v0_2;
  s32 a2;
  void *temp_v1;
  s32 var_a1;
  s32 var_s1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  a2 = *((s32 *) temp_v1);
  temp_v0_2 = *((s32 *) (((s8 *) temp_v1) + 4));
  if (temp_v0_2 < 0)
  {
    var_a1 = -temp_v0_2;
    var_s1 = 2;
  }
  else
  {
    u32 base = g_render_data_base;
    temp_v1 = *((void **)((s8 *)base + 0x8974) + temp_v0_2);
    var_s1 = (*((s32 *) (((s8 *) temp_v1) + 0x1350))) + 3;
    var_a1 = *((s32 *) (((s8 *) temp_v1) + 0xB9C));
  }
  configure_character_audio_resource_request(g_render_data_base + (var_s1 << 5) + 0x5C4, var_a1, a2, -1);
  *((s32 *) (((s8 *) arg1) + 0)) = var_s1;
  return 1;
}
