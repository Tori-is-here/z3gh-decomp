#include "m2c_prelude.h"

M2C_UNK update_render_state_words();
extern void *g_render_data_base;
extern s32 D_0042823C;

void func_001F6B60(void *arg0)
{
  s32 temp_a0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x20));
  if ((temp_a0 & 0x800) || (temp_a0 & 0x8000))
  {
    D_0042823C = 0;
    if (!((*((f32 *) (((s8 *) g_render_data_base) + 0x896C))) <= 0.0f))
    {
      update_render_state_words(0, 0x8000, 0, 0, 0);
    }
  }
}
