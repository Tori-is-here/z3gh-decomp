#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002ED840();
M2C_UNK func_002ED860();
M2C_UNK begin_fade_increment_with_callbacks();
extern M2C_UNK func_002F40A0[];
extern void *g_mode_reset_word_00428530;
extern void func_002F4050();

void func_002F40B0(void)
{
    func_002ED860(0x1000, 0);
    func_002ED840(7, -1, 0);
    set_task_callback(g_mode_reset_word_00428530, (TaskCallback)func_002F40A0);
    begin_fade_increment_with_callbacks(-1, &func_002F4050, 0);
}
