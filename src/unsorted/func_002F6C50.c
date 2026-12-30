#include "m2c_prelude.h"

M2C_UNK func_002838E0();
M2C_UNK func_0031C640();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_00426F88[];
extern void *g_mode_reset_word_0042853C;

void func_002F6C50(void)
{
  void *temp_v0;
  s8 *new_var;
  temp_v0 = allocate_pool_block(0xC, 0, D_00426F88, 0x62);
  g_mode_reset_word_0042853C = temp_v0;
  new_var = (s8 *) temp_v0;
  *((s32 *) (new_var + 8)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x107E3, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x107E4, 0, 0);
  func_0031C640();
  func_002838E0();
}
