#include "m2c_prelude.h"

s32 select_character_animation_variant_group();
extern s32 g_render_data_base;

s32 select_character_animation_variant_group_callback(void *arg0, void *arg1)
{
  int new_var2;
  int new_var;
  new_var2 = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = select_character_animation_variant_group(new_var = *((s32 *) (((s8 *) (new_var2 + g_render_data_base)) + 0x8974)));
  return 1;
}
