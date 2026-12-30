#include "m2c_prelude.h"
#include "character_animation_action_abi.h"

M2C_UNK evaluate_character_animation_condition();
M2C_UNK set_character_status_property_value_if_valid();
extern void *g_render_data_base;

s32 func_001CC920(void *arg0, void *arg1)
{
  s32 new_var3;
  s8 *new_var;
  void *temp_s0;
  void *new_var2;
  temp_s0 = *((void **) (((s8 *) (((s8 *) (((*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4))) + (s32) g_render_data_base)) + 0x8974));
  new_var2 = g_render_data_base;
  *((s8 *) (((s8 *) new_var2) + 0x8AF1)) = (s8) ((new_var3 = *((s32 *) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0x1354)))) + 0x1350))) + 1);
  new_var = (s8 *) temp_s0;
  *((s8 *) (new_var + 0x1FF8)) = -1;
  *((s32 *) (((s8 *) (*((void **) (new_var + 0x1354)))) + 0x1AC4)) = 0;
  func_001DE180(temp_s0, 0);
  evaluate_character_animation_condition(*((void **) (new_var + 0x1354)), 9);
  set_character_status_property_value_if_valid(*((void **) (new_var + 0x1354)), 0x1C, 1);
  return 1;
}
