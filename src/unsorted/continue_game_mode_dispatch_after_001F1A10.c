#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_002EB9F0();
extern s32 g_mode_runtime_reset_word_004281F0;
extern void continue_game_mode_dispatch_after_001F1920();

void continue_game_mode_dispatch_after_001F1A10(u8 *arg0)
{
    s32 new_var;
    M2C_UNK *var_v0;
    if (!leave_mode_if_requested() && (new_var = g_mode_runtime_reset_word_004281F0) != -1) {
        var_v0 = (&continue_game_mode_dispatch_after_001F1920 == 0)
                     ? ((void *)0)
                     : (&continue_game_mode_dispatch_after_001F1920);
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v0;
        func_002EB9F0(new_var);
    }
}
