#include "m2c_prelude.h"

M2C_UNK func_0026A390();
M2C_UNK func_002BD700();
M2C_UNK func_002C84C0();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern void *D_00428384;

void func_0026B0C0(void)
{
  void *temp_s0;
  void *temp_s1;
  void *temp_v0;
  temp_s0 = D_00428384;
  temp_v0 = *((void **) (((s8 *) temp_s0) + 0x10));
  temp_s1 = *((void **) (((s8 *) temp_v0) + 0x30));
  if (temp_v0 != ((void *) 0))
  {
    temp_v0 = ((s8 *) temp_s1) + 0;
    func_0026A390(temp_s1);
    func_002C84C0(*((s32 *) (((s8 *) temp_s1) + 0x90)));
    release_pool_block(*((void **) temp_v0));
    release_pool_block(*((void **) (((s8 *) temp_s1) + 4)));
    release_pool_block(*((void **) (((s8 *) temp_s1) + 8)));
    release_pool_block(*((void **) (((s8 *) temp_s1) + 0xC)));
    release_pool_block(temp_s1);
    retire_tcb_record(*((s32 *) (((s8 *) temp_s0) + 0x10)));
  }
  release_pool_block(temp_s0);
  D_00428384 = (void *) 0;
  func_002BD700();
}
