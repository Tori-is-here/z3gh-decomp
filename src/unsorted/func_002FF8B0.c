#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_00125858();
u8 * register_tcb();
extern M2C_UNK D_00427068[];
extern M2C_UNK D_00427058[];
extern void func_002FF600();

u8 *func_002FF8B0(s16 arg0)
{
  u8 *temp_v0;
  u8 *temp_s0;
  temp_s0 = register_tcb(&func_002FF600, 0, 0x6000, 8, 2, &D_00427058);
  temp_v0 = (*((u8 **) (((s8 *) temp_s0) + 0x30)) = allocate_pool_block(0x18, 0, &(*D_00427068), 0x47));
  memset_00125858(temp_v0, 0, 0x18);
  *((s16 *) (((s8 *) temp_v0) + 0xC)) = arg0;
  return temp_s0;
}
