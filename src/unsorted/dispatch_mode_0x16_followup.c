#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0026B150();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s8 D_0046A5D5[];
extern s8 D_0046A659[];
extern void advance_mode_0x16_handoff();

void dispatch_mode_0x16_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC) {
        var_v1_2 = (&advance_mode_0x16_handoff == 0) ? ((void *)0) : (&advance_mode_0x16_handoff);
        *((void **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 5:
            *D_0046A624 = 0;
            func_0026B150(*D_0046A5D5, *D_0046A659);
            break;
        }
    }
}
