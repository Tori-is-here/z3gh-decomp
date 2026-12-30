#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state(void *arg0, s32 arg1);

void func_001C07A0(void *arg0)
{
  update_character_contact_query_state(arg0, 0);
  if ((*((s8 *) (((s8 *) arg0) + 0x1FF9))) == 0)
  {
    *((f32 *) (((s8 *) arg0) + 0x44)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x1848)));
  }
  *((s32 *) (((s8 *) arg0) + 0x17BC)) = 0;
}
