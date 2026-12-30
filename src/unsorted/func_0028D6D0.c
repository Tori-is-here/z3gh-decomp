#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00422E88[];
extern u8 *D_004283CC;

void func_0028D6D0(void)
{
  M2C_UNK *new_var;
  u8 *temp_v0;
  temp_v0 = (D_004283CC = allocate_pool_block(0x18, 0, new_var = &(*D_00422E88), 0xF6));
  *((s32 *) (((s8 *) temp_v0) + 8)) = queue_file_read_by_id(0xF80, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = queue_file_read_by_id(0xF81, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = queue_file_read_by_id(0xF7F, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107FA, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107FB, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
}
