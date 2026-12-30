#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00427730[];
extern u8 *g_mode_reset_word_0042858C;

void func_0031C430(void)
{
  u8 *temp_v0;
  if (g_mode_reset_word_0042858C != ((u8 *) 0))
  {
    *((s8 *) (((s8 *) g_mode_reset_word_0042858C) + 0x10)) = (s8) ((*((s8 *) (((s8 *) g_mode_reset_word_0042858C) + 0x10))) + 1);
    return;
  }
  temp_v0 = (g_mode_reset_word_0042858C = allocate_pool_block(0x14, 0, &(*D_00427730), 0x64));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107A7, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107A8, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s8 *) (((s8 *) temp_v0) + 0x10)) = 1;
}
