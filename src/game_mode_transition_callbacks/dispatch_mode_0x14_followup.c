#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_002C1390();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s16 D_004281F8;
void advance_mode_0x13_from_mode_0x14_handoff();

void dispatch_mode_0x14_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (&advance_mode_0x13_from_mode_0x14_handoff == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_mode_0x13_from_mode_0x14_handoff;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 19:
            *D_0046A624 = 1;
            func_002C1390(D_004281F8, 0);
            break;

        case 5:
            initialize_game_mode_runtime(5, g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
