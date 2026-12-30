#include "m2c_prelude.h"

extern void *g_render_data_base;

void func_001AEE40(void)
{
  *((f32 *) (((s8 *) g_render_data_base) + 0x8950)) = (f32) (*((f32 *) (((s8 *) g_render_data_base) + 0x894C)));
  *((f32 *) (((s8 *) g_render_data_base) + 0x894C)) = (*((f32 *) (((s8 *) g_render_data_base) + 0x894C))) + (*((f32 *) (((s8 *) g_render_data_base) + 0x8930)));
  if (!((*((f32 *) (((s8 *) g_render_data_base) + 0x894C))) <= 1e8f))
  {
    *((f32 *) (((s8 *) g_render_data_base) + 0x8950)) = 0.0f;
    *((f32 *) (((s8 *) g_render_data_base) + 0x894C)) = (f32) (*((f32 *) (((s8 *) g_render_data_base) + 0x8930)));
  }
}
