#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_001F3620();
M2C_UNK begin_fade_decrement();
extern void *g_mode_reset_word_00428530;
extern void func_002F3FD0();

void func_002F4050(void)
{
    set_task_callback(g_mode_reset_word_00428530, func_002F3FD0);
    begin_fade_decrement(-1, 0);
    func_001F3620(1, 0);
}
