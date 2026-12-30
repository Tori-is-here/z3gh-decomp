#include "m2c_prelude.h"

s32 * allocate_pool_block();
M2C_UNK memset_00125858();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern M2C_UNK D_00426B08[];
extern s32 *D_00428508;

void func_002EA0B0(void)
{
  s32 *temp_s0;
  if (D_00428508 != ((void *) 0))
  {
    release_pool_block(D_00428508);
    D_00428508 = (void *) 0;
  }
  D_00428508 = allocate_pool_block(0x1C, 0, &D_00426B08, 0x907);
  memset_00125858(D_00428508, 0, 0x1C);
  temp_s0 = D_00428508;
  *((s32 *) (((s8 *) temp_s0) + 0)) = queue_file_read_by_id(0x107CE, 0, 0);
  *((s32 *) (((s8 *) D_00428508) + 8)) = 1;
}
