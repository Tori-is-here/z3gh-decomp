#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
extern void *g_mode_reset_word_00428464;

void func_002A1250(void)
{
    u8 *temp_a0;
    u8 *new_var;
    new_var = ((u8 *)g_mode_reset_word_00428464) + 0x19D;
    if (*((s8 *)(((s8 *)g_mode_reset_word_00428464) + 0x19D)) == 2) {
        *((s8 *)(((s8 *)g_mode_reset_word_00428464) + 0x19D)) = 1;
        new_var++;
        new_var -= 1;
    }
    temp_a0 = (u8 *)(*((s32 *)(((s8 *)g_mode_reset_word_00428464) + 0x28)));
    if (temp_a0 != 0) {
        retire_tcb_record(temp_a0, new_var);
    }
    *((s32 *)(((s8 *)g_mode_reset_word_00428464) + 0x28)) = 0;
}
