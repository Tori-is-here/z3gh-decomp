#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00422CA0[];
extern u8 *g_mode_reset_word_004283B0;

void func_002838E0(void)
{
  u8 *temp_v0;
  if (g_mode_reset_word_004283B0 != ((u8 *) 0))
  {
    *((s8 *) (((s8 *) g_mode_reset_word_004283B0) + 0x10)) = (s8) ((*((s8 *) (((s8 *) g_mode_reset_word_004283B0) + 0x10))) + 1);
    return;
  }
  temp_v0 = (g_mode_reset_word_004283B0 = allocate_pool_block(0x14, 0, &(*D_00422CA0), 0x145));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107EA, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107EB, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s8 *) (((s8 *) temp_v0) + 0x10)) = 1;
}
