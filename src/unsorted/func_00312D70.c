#include "m2c_prelude.h"

M2C_UNK func_002C5530();
M2C_UNK func_002C7D60();
M2C_UNK retire_tcb_record();
extern void *g_mode_reset_word_00428564;

void func_00312D70(void)
{
    if (g_mode_reset_word_00428564 != 0) {
        retire_tcb_record(g_mode_reset_word_00428564);
        g_mode_reset_word_00428564 = 0;
    }
    func_002C5530();
    func_002C7D60();
}
