#include "m2c_prelude.h"

M2C_UNK func_002BD930();
u8 * allocate_pool_block();
M2C_UNK memset_00125858();
u8 * register_tcb();
extern M2C_UNK D_00427048[];
extern M2C_UNK D_00427038[];
extern u8 *D_0042854C;
extern void func_002FEAE0();

u8 *func_002FED80(void)
{
  u8 *temp_s0;
  u8 *temp_s1;
  u8 *temp_v0;
  temp_s0 = D_0042854C;
  *((u8 **) (((s8 *) temp_s0) + 0x18)) = (temp_v0 = register_tcb(&func_002FEAE0, 0, 0x6000, 8, 2, D_00427038));
  temp_s0 = temp_v0;
  *((u8 **) (((s8 *) temp_s0) + 0x30)) = (temp_s1 = allocate_pool_block(0x64, 0, D_00427048, 0x6D));
  memset_00125858(temp_s1, 0, 0x64);
  *((s32 *) (((s8 *) temp_s1) + 0x44)) = 0x43700000;
  *((s32 *) (((s8 *) temp_s1) + 0x48)) = 0x42A00000;
  *((s16 *) (((s8 *) temp_s1) + 0x50)) = -1;
  *((s16 *) (((s8 *) temp_s1) + 0x52)) = -1;
  *((s16 *) (((s8 *) temp_s1) + 0x54)) = -1;
  *((s16 *) (((s8 *) temp_s1) + 0x56)) = -1;
  *((s16 *) (((s8 *) temp_s1) + 0x58)) = -1;
  *((s16 *) (((s8 *) temp_s1) + 0x5A)) = -1;
  *((s16 *) (((s8 *) temp_s1) + 0x5C)) = -1;
  *((s16 *) (((s8 *) temp_s1) + 0x5E)) = -1;
  func_002BD930();
  return temp_s0;
}
