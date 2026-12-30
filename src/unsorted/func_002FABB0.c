#include "m2c_prelude.h"

void * allocate_pool_block();
s32 queue_file_read_by_id();
extern s32 D_00427008[];
extern void *D_00428548;

void func_002FABB0(void)
{
  void *temp_v0;
  temp_v0 = (D_00428548 = allocate_pool_block(0x10, 0, D_00427008, 0x89));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107DF, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107E0, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = queue_file_read_by_id(0xF7C, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
}
