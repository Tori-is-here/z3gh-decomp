#include "m2c_prelude.h"

M2C_UNK func_002E9FB0();
M2C_UNK func_002ED7D0();
M2C_UNK retire_tcb_record();
extern s32 g_mode_reset_word_00428530;

void func_002F43D0(void) {
    func_002ED7D0();
    func_002E9FB0();
    retire_tcb_record(g_mode_reset_word_00428530);
    g_mode_reset_word_00428530 = 0;
}
