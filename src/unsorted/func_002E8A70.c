#include "m2c_prelude.h"

M2C_UNK flush_render_queue_records();
M2C_UNK set_render_runtime_word_00231E00();
extern void *g_mode_reset_word_00428500;
extern s16 D_004960B4;

void func_002E8A70(void)
{
  M2C_UNK (*temp_v0)();
  s16 *new_var;
  M2C_UNK (*temp_v0_2)();
  void *temp_s0;
  temp_s0 = g_mode_reset_word_00428500;
  set_render_runtime_word_00231E00(*(s16 *)0x004960B4);
  temp_v0 = *((M2C_UNK (**)()) (((s8 *) temp_s0) + 0x370));
  if (temp_v0 != ((void *) 0))
  {
    temp_v0();
  }
  temp_v0_2 = *((M2C_UNK (**)()) (((s8 *) temp_s0) + 0x39C));
  if (temp_v0_2 != ((void *) 0))
  {
    temp_v0_2();
  }
  flush_render_queue_records();
}
