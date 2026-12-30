#include "m2c_prelude.h"

M2C_UNK func_002BD930();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00427028[];
extern u8 *D_0042854C;

void func_002FD100(void)
{
  u8 *temp_v0;
  if (D_0042854C != ((u8 *) 0))
  {
    *((s16 *) (((s8 *) D_0042854C) + 0x1C)) = (s16) ((*((s16 *) (((s8 *) D_0042854C) + 0x1C))) + 1);
    return;
  }
  D_0042854C = (temp_v0 = allocate_pool_block(0x20, 0, &(*D_00427028), 0x9A));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107EE, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107EF, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = queue_file_read_by_id(0x107C8, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
  *((s16 *) (((s8 *) temp_v0) + 0x1C)) = 1;
  func_002BD930();
}
