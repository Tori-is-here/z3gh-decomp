#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 queue_file_read_by_id();
extern M2C_UNK D_00427690[];
extern u8 *D_00428574;

void func_00319250(void)
{
  u8 *temp_v0;
  if (D_00428574 != ((u8 *) 0))
  {
    *((s16 *) (((s8 *) D_00428574) + 0x10)) = (s16) ((*((s16 *) (((s8 *) D_00428574) + 0x10))) + 1);
    return;
  }
  temp_v0 = (D_00428574 = allocate_pool_block(0x14, 0, &(*D_00427690), 0x72));
  *((s32 *) (((s8 *) temp_v0) + 0)) = queue_file_read_by_id(0x107DF, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 4)) = queue_file_read_by_id(0x107E0, 0, 0);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s16 *) (((s8 *) temp_v0) + 0x10)) = 1;
}
