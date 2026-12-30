#include "m2c_prelude.h"

M2C_UNK reset_character_animation_record_resources();
extern s32 g_render_data_base;

s32 func_001CD900(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  reset_character_animation_record_resources(*((s32 *) (((s8 *) (new_var + g_render_data_base)) + 0x8974)), 0);
  return 1;
}
