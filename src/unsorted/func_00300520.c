#include "m2c_prelude.h"

M2C_UNK func_002BD930();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00427090[];
extern void *D_00428550;

void func_00300520(void)
{
  M2C_UNK *new_var;
  void *temp_v0;
  D_00428550 = (temp_v0 = allocate_pool_block(0x14, 0, D_00427090, 0x58));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107F4, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107F5, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  func_002BD930();
}
