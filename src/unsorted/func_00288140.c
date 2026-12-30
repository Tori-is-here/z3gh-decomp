#include "m2c_prelude.h"

M2C_UNK func_002BD930();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00422D30[];
extern u8 *g_mode_reset_word_004283BC;

void func_00288140(s32 side)
{
  u8 *temp_v0;
  (void)side;
  if (g_mode_reset_word_004283BC != ((u8 *) 0))
  {
    *((s32 *) (((s8 *) g_mode_reset_word_004283BC) + 0x10)) = (s32) ((*((s32 *) (((s8 *) g_mode_reset_word_004283BC) + 0x10))) + 1);
    return;
  }
  temp_v0 = (g_mode_reset_word_004283BC = allocate_pool_block(0x14, 0, &(*D_00422D30), 0x67));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107EC, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107ED, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 1;
  func_002BD930();
}
