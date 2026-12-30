#include "m2c_prelude.h"

M2C_UNK func_001AA480();
M2C_UNK func_001AE020();
void func_001B1010(s32 resume);
M2C_UNK func_001EA6C0();
M2C_UNK func_00218020();
M2C_UNK func_0021BB00();
M2C_UNK func_0021ECF0();
M2C_UNK func_002D48D0();
M2C_UNK dispatch_character_action_callback();
M2C_UNK rebuild_background_render_tasks();
void restart_lighting_main_task(void);
M2C_UNK teardown_character_render_records_and_reinitialize();
M2C_UNK thunk_FUN_002361f0_001EA290();
extern M2C_UNK D_0041F950[];
extern u8 *D_00428160;

void func_001B2D60(void)
{
    u8 *new_var;
    dispatch_character_action_callback(3, 0);
    dispatch_character_action_callback(4, 0);
    func_001B1010(1);
    new_var = D_00428160;
    *((s32 *)(new_var + 0x8960)) = 0x3F800000;
    *((s32 *)(new_var + 0x8964)) = 0x3CCCCCCD;
    func_001AE020();
    teardown_character_render_records_and_reinitialize();
    func_001AA480();
    restart_lighting_main_task();
    rebuild_background_render_tasks();
    func_0021ECF0();
    func_00218020();
    func_001EA6C0();
    func_0021BB00();
    thunk_FUN_002361f0_001EA290();
    func_002D48D0();
    ((void (**)(void))D_0041F950)[*((s32 *)(D_00428160 + 0x8938))]();
}
