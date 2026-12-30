#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_00125858();
u8 * register_tcb();
M2C_UNK set_global_flag_001F35C0();
extern M2C_UNK D_00426F88[];
extern M2C_UNK D_00426F78[];
extern u8 *g_mode_reset_word_0042853C;
extern void func_002F6840();

void func_002F6B90(s32 arg0)
{
  u8 *temp_s0;
  u8 *temp_v0;
  s32 *temp_s1;
  u8 *temp_v0_2;

  temp_s0 = g_mode_reset_word_0042853C;
  temp_v0 = register_tcb(&func_002F6840, 0, 0x2000, 8, 2, D_00426F78);
  *((u8 **) (temp_s0 + 8)) = temp_v0;
  temp_s1 = (s32 *) (temp_v0 + 0x30);
  *((u8 **) temp_s1) = temp_v0_2 = allocate_pool_block(0x68, 0, D_00426F88, 0x8B);
  temp_s1[1] = 0xA;
  memset_00125858(temp_v0_2, 0, 0x68);
  *((s8 *) (temp_v0_2 + 0x51)) = (s8) (arg0 == 0);
  *((s8 *) (temp_v0_2 + 0x52)) = (s8) (arg0 == 2);
  set_global_flag_001F35C0();
}
