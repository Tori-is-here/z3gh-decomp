#include "m2c_prelude.h"
#include "mode_exit.h"

/* Warning: missing "jr $ra" in last block of dispatch_mode_0x13_followup (.L001EC330). */

M2C_UNK func_001B3090();
M2C_UNK func_0026B150();
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s8 D_0046A5D5[];
extern s8 D_0046A659[];
extern void advance_mode_0x13_handoff();

void dispatch_mode_0x13_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (advance_mode_0x13_handoff == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_mode_0x13_handoff;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (D_004281F0) {
        case 5:
            *D_0046A624 = 0;
            func_0026B150(*D_0046A5D5, *D_0046A659);
            break;

        case 20:
            *D_0046A624 = 1;
            func_001B3090(D_004281F0);
            break;

        case 21:
            *D_0046A624 = 1;
            func_001B3090(D_004281F0);
            break;
        }
    }
}
