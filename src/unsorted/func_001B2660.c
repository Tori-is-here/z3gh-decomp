#include "m2c_prelude.h"

M2C_UNK rebuild_background_render_tasks();
extern M2C_UNK (*D_old_004682E8)();
extern u8 *D_00428160;

s32 func_001B2660(void)
{
  u8 *new_var;
  new_var = D_00428160;
  if (D_00428160 == ((void *) 0))
  {
    return 0;
  }
  *((s16 *) (((s8 *) D_00428160) + 0x8988)) = -1;
  *((s16 *) (((s8 *) new_var) + 0x8984)) = 0;
  rebuild_background_render_tasks();
  (*(M2C_UNK (**)())0x0041F958)();
  return 0;
}
