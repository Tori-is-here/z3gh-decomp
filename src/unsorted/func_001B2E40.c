#include "m2c_prelude.h"

M2C_UNK func_001AA460();
M2C_UNK func_001CA0D0();
M2C_UNK func_001E61C0();
M2C_UNK func_001EA6A0();
M2C_UNK func_00217EA0();
M2C_UNK func_0021ECB0();
M2C_UNK func_002D4870();
M2C_UNK background_render_empty_hook();
M2C_UNK clear_character_audio_stop_check_task();
M2C_UNK memset_00125858();
M2C_UNK thunk_FUN_001EA270();
extern s32 g_render_data_base;
extern u8 D_0044AF10[];

void func_001B2E40(void) {
    func_001CA0D0();
    func_001AA460();
    func_001E61C0();
    background_render_empty_hook();
    func_0021ECB0();
    func_00217EA0();
    func_001EA6A0();
    clear_character_audio_stop_check_task();
    thunk_FUN_001EA270();
    func_002D4870();
    memset_00125858(&D_0044AF10, 0, 0x8B00);
    g_render_data_base = 0;
}
