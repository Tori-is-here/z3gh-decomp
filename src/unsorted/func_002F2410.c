#include "m2c_prelude.h"

M2C_UNK memset_00125858();
s32 register_tcb(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern u8 D_00426E50[];
M2C_UNK set_global_flag_001F35C0();
M2C_UNK update_gs_display_mode();
extern void *g_mode_reset_word_0042852C;
extern void func_002F22E0();

void func_002F2410(void)
{
  s32 temp_v0;
  int new_var;
  void *temp_s0;
  temp_s0 = g_mode_reset_word_0042852C;
  temp_v0 = register_tcb(&func_002F22E0, 0, 0x1001, 8, 2, D_00426E50);
  *((s32 *) (((s8 *) temp_s0) + 4)) = temp_v0;
  memset_00125858(temp_v0 + 0x30, 0, 0x14);
  update_gs_display_mode(0);
  set_global_flag_001F35C0();
}
