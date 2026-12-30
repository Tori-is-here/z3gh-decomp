#include "m2c_prelude.h"

s32 find_character_animation_scale_key_index();
extern void *D_00427A04;

void func_0022A360(void *arg0)
{
  s32 new_var[2];
  void *temp_s1;
  temp_s1 = D_00427A04;
  new_var[0] = find_character_animation_scale_key_index(*((s32 *) (((s8 *) arg0) + 0)));
  new_var[1] = find_character_animation_scale_key_index(*((s32 *) (((s8 *) arg0) + 4)));
  *((s32 *) (((s8 *) temp_s1) + 0x10B0)) = (s32) ((*((s32 *) (((s8 *) temp_s1) + 0x10B0))) | 4);
  *((s32 *) (((s8 *) temp_s1) + 0x10B4)) = new_var[0];
  *((s32 *) (((s8 *) temp_s1) + 0x10B8)) = new_var[1];
}
