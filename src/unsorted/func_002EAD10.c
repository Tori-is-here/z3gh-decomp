#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_001F35C0(void);
extern void func_002E71D0();
extern u8 *g_mode_reset_word_00428500;
extern s32 D_00426C20[];
extern void func_002E90E0();

void func_002EAD10(void)
{
  u8 *temp_s0;
  temp_s0 = g_mode_reset_word_00428500;
  *((s32 *) (((s8 *) temp_s0) + 0x348)) = register_tcb(&func_002E90E0, 0, 0x5000, 0x4000, 2, D_00426C20);
  *((s32 *) (((s8 *) temp_s0) + 0x444)) = 0;
  *((void **) (((s8 *) temp_s0) + 0x370)) = (void *)func_002E71D0;
  set_global_flag_001F35C0();
}
