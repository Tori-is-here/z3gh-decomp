#include "m2c_prelude.h"
#include "mode_exit.h"

/* Warning: missing "jr $ra" in last block of dispatch_scene_mode_0x18_followup_callback (.L001EB598). */

M2C_UNK func_001B3090();
M2C_UNK begin_scene_effect_resource_sequence();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s8 D_004281F8;
extern void advance_scene_mode_runtime_handoff();

void dispatch_scene_mode_0x18_followup_callback(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (&advance_scene_mode_runtime_handoff == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_scene_mode_runtime_handoff;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 23:
            *D_0046A624 = 1;
            begin_scene_effect_resource_sequence(D_004281F8);
            break;

        case 25:
            *D_0046A624 = 1;
            func_001B3090(g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
