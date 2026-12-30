#include "m2c_prelude.h"

M2C_UNK func_002838E0();
M2C_UNK func_0031C640();
void * allocate_pool_block();
s32 queue_file_read_by_id();
extern s32 D_00422D00[];
extern void *D_004283B8;

void func_00285860(void)
{
  s8 *new_var;
  void *temp_v0;
  temp_v0 = allocate_pool_block(0x1C, 0, D_00422D00, 0x70);
  new_var = (s8 *) temp_v0;
  D_004283B8 = temp_v0;
  *((s32 *) (new_var + 0x14)) = 0;
  *((s32 *) (new_var + 0)) = queue_file_read_by_id(0x10808, 0, 0);
  *((s32 *) (new_var + 4)) = queue_file_read_by_id(0x10809, 0, 0);
  *((s32 *) (new_var + 8)) = 0;
  *((s32 *) (new_var + 0xC)) = 0;
  *((s32 *) (new_var + 0x10)) = 0;
  *((s32 *) (new_var + 0x14)) = 0;
  *((s32 *) (new_var + 0x18)) = 0;
  func_0031C640();
  func_002838E0();
  func_002838E0();
}
