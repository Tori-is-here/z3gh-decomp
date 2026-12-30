#include "m2c_prelude.h"
#include "mode_exit.h"

/* Warning: missing "jr $ra" in last block of dispatch_mode_0x04_followup (.L001EE9D0). */

M2C_UNK func_001B3090();
M2C_UNK func_002EB9A0();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern void advance_mode_0x04_handoff();

void dispatch_mode_0x04_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (&advance_mode_0x04_handoff == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_mode_0x04_handoff;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 2:
            *D_0046A624 = 0;
            func_002EB9A0(g_mode_runtime_reset_word_004281F0);
            break;

        case 3:
            *D_0046A624 = 0;
            func_001B3090(g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
