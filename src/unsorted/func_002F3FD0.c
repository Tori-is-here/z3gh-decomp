#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_001F3610();
s32 func_002ED7B0();
extern void *g_mode_reset_word_00428530;
extern s8 D_00428534;
extern void func_002F3F20();

void func_002F3FD0(void)
{
    if (func_002ED7B0() != 1 && func_002ED7B0() != 2) {
        if (D_00428534 != 0) {
            set_task_callback(g_mode_reset_word_00428530, func_002F3F20);
        } else {
            func_001F3610();
            *((M2C_UNK **)(((s8 *)g_mode_reset_word_00428530) + 0x1C)) = 0;
        }
    }
}
