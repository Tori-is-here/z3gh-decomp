#include "m2c_prelude.h"

M2C_UNK func_002C56A0();
s32 register_tcb();
M2C_UNK set_global_flag_001F35C0();
extern s32 g_mode_reset_word_00428564;
extern u8 D_004274F8[];
extern void func_00312CC0();

void func_00312DB0(void)
{
  set_global_flag_001F35C0();
  g_mode_reset_word_00428564 = register_tcb(&func_00312CC0, 0, 0xA000, 2, 0x80000, D_004274F8);
  func_002C56A0(0xB000, 0x80000);
}
