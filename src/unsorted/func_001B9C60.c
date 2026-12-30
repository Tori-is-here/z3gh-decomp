#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
M2C_UNK set_character_animation_transform();
M2C_UNK update_character_contact_query_state();
extern M2C_UNK (*D_0041FB18[])(void *);

void func_001B9C60(void *arg0)
{
  advance_character_frame_state_with_unit_scale(arg0, 0);
  if ((*((s32 *) (((s8 *) arg0) + 0xC64))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0x1868)) = 1;
    set_character_animation_transform(arg0);
    *((s8 *) (((s8 *) arg0) + 0x2004)) = 1;
    *((s8 *) (((s8 *) arg0) + 0x1FFB)) = 1;
    *((s16 *) (((s8 *) arg0) + 0xCB6)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x2006)) = 0;
    D_0041FB18[0](arg0);
    record_character_animation_status_event(1, arg0);
  }
  update_character_contact_query_state(arg0, 0);
  *((f32 *) (((s8 *) arg0) + 0x44)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x1848)));
}
