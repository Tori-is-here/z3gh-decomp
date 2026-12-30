#include "m2c_prelude.h"

M2C_UNK func_001F2300();
s32 allocate_pool_block();
M2C_UNK memcpy_001256A0();
M2C_UNK release_pool_block();
extern M2C_UNK D_00426B08[];
extern s8 D_0046A5D6[];
extern s8 D_00543C90[];

void func_002EA140(void)
{
  s32 temp_v0;
  char new_var;
  temp_v0 = allocate_pool_block(0xD6C0, 0, &(*D_00426B08), 0x8F0);
  new_var = ((*D_0046A5D6) & 0xFFu) & 0xFFFFu;
  memcpy_001256A0(temp_v0, (&(*D_00543C90)) - (-(new_var * 0xD6C0)), 0xD6C0);
  func_001F2300(temp_v0, 0xD6C0);
  release_pool_block(temp_v0);
}
