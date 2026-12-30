#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK prepare_then_dispatch_scene_runtime_mode();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern void advance_game_mode_transition_callback();

void run_game_mode_transition_callback(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (&advance_game_mode_transition_callback == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_game_mode_transition_callback;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 24:
            *D_0046A624 = 1;
            prepare_then_dispatch_scene_runtime_mode(5, g_mode_runtime_reset_word_004281F0);
            break;

        case 5:
            initialize_game_mode_runtime(5, g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
