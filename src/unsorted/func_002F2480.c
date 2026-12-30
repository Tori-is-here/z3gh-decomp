#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_00426E60[];
extern void *g_mode_reset_word_0042852C;

void func_002F2480(void)
{
  void *temp_v0;
  g_mode_reset_word_0042852C = (temp_v0 = allocate_pool_block(8, 0, &D_00426E60, 0x10F));
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x10A8A, 0, 0);
}
