#include "m2c_prelude.h"

M2C_UNK memset_00125858();
s32 queue_file_read_by_id();
u8 * register_tcb(void *a0, s32 a1, unsigned long a2, s32 a3, s32 t0, void *t1);
extern M2C_UNK func_002ED710[];
extern M2C_UNK D_00426D48[];
extern u8 *g_mode_reset_word_00428524;

void func_002ED860(unsigned long arg0, s32 unused_mode)
{
  s32 *new_var;
  u8 *temp_s0;
  g_mode_reset_word_00428524 = register_tcb(&(*func_002ED710), 0, arg0, 0x200, 2, &(*D_00426D48));
  temp_s0 = ((u8 *) g_mode_reset_word_00428524) + 0x30;
  new_var = (s32 *) (((s8 *) g_mode_reset_word_00428524) + 0x30);
  memset_00125858(temp_s0, 0, 0x30);
  *new_var = queue_file_read_by_id(0x107E9, 0, 0);
  *((s32 *) (((s8 *) temp_s0) + 4)) = queue_file_read_by_id(0x107E7, 0, 0);
  *((s32 *) (((s8 *) temp_s0) + 8)) = queue_file_read_by_id(0x107E8, 0, 0);
  *((s32 *) (((s8 *) temp_s0) + 0x18)) = 1;
}
