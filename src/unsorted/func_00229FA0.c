#include "m2c_prelude.h"

void func_0025E810(s32 a, s32 b);
void func_0025E920(s32 a, float f);
s32 find_character_animation_scale_key_index();

void func_00229FA0(void *arg0)
{
  s32 temp_a0;
  s32 temp_v0;

  temp_a0 = *((s32 *) (((s8 *) arg0) + 0));
  if (temp_a0 == -1) {
    if ((*((s32 *) (((s8 *) arg0) + 4))) == 0) {
      func_0025E810(0, 2);
      func_0025E810(1, 2);
    } else {
      func_0025E920(0, 1.0f);
      func_0025E920(1, 1.0f);
    }
  } else {
    temp_v0 = find_character_animation_scale_key_index(temp_a0);
    if ((*((s32 *) (((s8 *) arg0) + 4))) == 0) {
      func_0025E810(temp_v0, 2);
    } else {
      func_0025E920(temp_v0, 1.0f);
    }
  }
}
