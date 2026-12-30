#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0031C850();
M2C_UNK prepare_then_dispatch_scene_runtime_mode();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s16 D_004281F8;
extern void advance_mode_0x1a_branch_handoff();

void dispatch_mode_0x1a_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (&advance_mode_0x1a_branch_handoff == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_mode_0x1a_branch_handoff;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 24:
            *D_0046A624 = 1;
            prepare_then_dispatch_scene_runtime_mode();
            break;

        case 27:
            *D_0046A624 = 1;
            func_0031C850(D_004281F8);
            break;

        case 5:
            initialize_game_mode_runtime(5, g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
