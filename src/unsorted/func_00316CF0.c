#include "m2c_prelude.h"

M2C_UNK func_002838E0();
M2C_UNK func_00319250();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern s32 D_00427660[];
extern void *D_00428570;

void func_00316CF0(void)
{
  s8 *new_var;
  void *temp_v0;
  temp_v0 = allocate_pool_block(0x14, 0, D_00427660, 0x6B);
  new_var = (s8 *) temp_v0;
  D_00428570 = temp_v0;
  *((s32 *) (new_var + 0xC)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x107E3, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x107E4, 0, 0);
  func_002838E0();
  func_00319250();
}
