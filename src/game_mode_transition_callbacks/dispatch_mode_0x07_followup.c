#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0029F320();
M2C_UNK func_002A3580();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern void advance_mode_0x08_group_handoff();

void dispatch_mode_0x07_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (&advance_mode_0x08_group_handoff == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_mode_0x08_group_handoff;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 6:
            *D_0046A624 = 1;
            func_002A3580(g_mode_runtime_reset_word_004281F0);
            break;

        case 8:
            *D_0046A624 = 1;
            func_0029F320(g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
