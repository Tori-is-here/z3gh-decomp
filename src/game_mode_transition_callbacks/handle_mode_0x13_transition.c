#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_001B33D0();
M2C_UNK func_0026B270();
extern s32 g_mode_runtime_reset_word_004281F0;
extern s8 D_0046A5B1[];
extern s16 D_0057E7F2[];
extern void dispatch_mode_0x13_followup();

void handle_mode_0x13_transition(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(dispatch_mode_0x13_followup);
        switch (g_mode_runtime_reset_word_004281F0) {
        case 5:
            func_0026B270(g_mode_runtime_reset_word_004281F0);
            break;

        case 20:
            *D_0046A5B1 = 4;
            func_001B33D0(0);
            break;

        case 21:
            *D_0046A5B1 = 5;
            func_001B33D0(*D_0057E7F2);
            break;
        }
    }
}
