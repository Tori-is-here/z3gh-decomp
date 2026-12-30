#include "m2c_prelude.h"

M2C_UNK func_002838E0();
M2C_UNK func_00319250();
u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_004275E0[];
extern u8 *D_0042856C;

void func_00315820(void)
{
  u8 *temp_v0;
  M2C_UNK *new_var2;
  s8 *new_var;
  temp_v0 = allocate_pool_block(0x14, 0, new_var2 = &(*D_004275E0), 0x72);
  D_0042856C = temp_v0;
  new_var = (s8 *) temp_v0;
  *((s32 *) (new_var + 8)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x107E3, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x107E4, 0, 0);
  func_002838E0();
  func_00319250();
}
