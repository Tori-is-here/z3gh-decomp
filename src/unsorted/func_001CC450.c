#include "m2c_prelude.h"

M2C_UNK func_001E2EF0();
typedef struct {
    u8 prefix[0x8974];
    u8 *entity[4];
} AnimationGlobals;

extern AnimationGlobals *g_render_data_base;

s32 func_001CC450(u8 *arg0, u8 *arg1)
{
  s32 var_a0;
  s32 temp_s0;
  u8 *temp_s1;
  u8 *temp_v1;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_s0 = *((s32 *) (((s8 *) temp_v1) + 0));
  temp_s1 = g_render_data_base->entity[*(s32 *)(temp_v1 + 4)];
  func_001E2EF0(temp_s1);
  var_a0 = 0;
  if (temp_s0 != 0)
  {
    var_a0 = (*((s32 *) (((s8 *) temp_s1) + 0x1350))) + 1;
  }
  *((s16 *) (((u8 *)g_render_data_base) + 0x8992)) = var_a0;
  return 1;
}
