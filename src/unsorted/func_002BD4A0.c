#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002BCB20();
M2C_UNK func_002BCD40();
M2C_UNK func_002BD060();
extern void *g_mode_reset_word_004284D4;
extern void func_002BD310();

void func_002BD4A0(void *arg0)
{
    s32 temp_s0;
    void *temp_s1;
    temp_s1 = g_mode_reset_word_004284D4;
    temp_s0 = *((s32 *)(((s8 *)arg0) + 0x30));
    func_002BD060(temp_s0);
    func_002BCD40(temp_s0);
    func_002BCB20();
    *((s32 *)(((s8 *)temp_s1) + 0x28)) = (temp_s0 = 1);
    set_task_callback(arg0, func_002BD310);
}
