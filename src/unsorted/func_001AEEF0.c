#include "m2c_prelude.h"

M2C_UNK func_001AE270();
M2C_UNK begin_fade_increment_with_callbacks();
M2C_UNK set_character_resource_pool_mode_flags();
extern void *g_render_data_base;
extern u8 D_004C71A0[];
extern void func_001B2410();

void func_001AEEF0(void)
{
  s8 *new_var;
  new_var = (s8 *) g_render_data_base;
  *((s32 *) (new_var + 0x8938)) = 8;
  *((s32 *) (new_var + 0x894C)) = 0;
  *((s32 *) (new_var + 0x8950)) = 0;
  set_character_resource_pool_mode_flags(-1, 1);
  func_001AE270(&D_004C71A0);
  begin_fade_increment_with_callbacks(-1, &func_001B2410, 0);
}
