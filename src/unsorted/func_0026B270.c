#include "m2c_prelude.h"

M2C_UNK func_002BD930();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern u8 D_004229C0[];
extern void *D_00428384;

void func_0026B270(void)
{
  void *temp_v0;
  s8 *new_var;
  temp_v0 = allocate_pool_block(0x14, 0, D_004229C0, 0xB3);
  D_00428384 = temp_v0;
  new_var = (s8 *) temp_v0;
  *((s32 *) (new_var + 0x10)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x107F0, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x107F1, 0, 0);
  *((s32 *) (new_var + 8)) = queue_file_read_by_id(0xF7D, 0, 0);
  *((s32 *) (new_var + 0xC)) = queue_file_read_by_id(0xF7E, 0, 0);
  func_002BD930();
}
