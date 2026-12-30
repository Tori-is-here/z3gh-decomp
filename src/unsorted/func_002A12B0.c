#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(s32);
extern void *g_mode_reset_word_00428464;
extern void func_002A0640();
extern u8 D_004231B8[];

void func_002A12B0(s32 arg0, s32 arg1, s8 arg2)
{
  s32 temp_a0;
  *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x1A0)) = arg0;
  *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x1A4)) = arg1;
  *((s8 *) (((s8 *) g_mode_reset_word_00428464) + 0x19E)) = arg2;
  *((s8 *) (((s8 *) g_mode_reset_word_00428464) + 0x19D)) = 0;
  temp_a0 = *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x28));
  if (temp_a0 != 0)
  {
    retire_tcb_record(temp_a0);
  }
  *((s32 *) (((s8 *) g_mode_reset_word_00428464) + 0x28)) = register_tcb(func_002A0640, 0, arg0, 2, arg1, D_004231B8);
}
