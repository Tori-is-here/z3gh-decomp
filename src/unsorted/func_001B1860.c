#include "m2c_prelude.h"

extern void *g_render_data_base;

void func_001B1860(void)
{
  *((s8 *) (((s8 *) g_render_data_base) + 0x89B5)) = (s8) (1 - (*(((s8 *) g_render_data_base) + 0x89B5)));
}
