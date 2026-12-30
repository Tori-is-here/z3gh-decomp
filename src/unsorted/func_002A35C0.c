#include "m2c_prelude.h"

void * allocate_pool_block();
M2C_UNK memset_00125858();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern u8 D_004260E8[];
extern void *g_mode_reset_word_0042846C;

void func_002A35C0(void)
{
  int new_var;
  void *new_var2;
  if (g_mode_reset_word_0042846C != ((void *) 0))
  {
    release_pool_block(g_mode_reset_word_0042846C);
  }
  g_mode_reset_word_0042846C = allocate_pool_block(0xE0, 0, D_004260E8, 0x56);
  memset_00125858(g_mode_reset_word_0042846C, 0, 0xE0);
  *((s32 *) (((s8 *) g_mode_reset_word_0042846C) + 0xD0)) = -1;
  *((s32 *) (((s8 *) (new_var2 = g_mode_reset_word_0042846C)) + 0)) = queue_file_read_by_id(0x107B7, 0, 1, (void *) (-1));
  *((s32 *) (((s8 *) g_mode_reset_word_0042846C) + 4)) = queue_file_read_by_id(0x107B8, new_var = 0, 1, new_var2);
}
