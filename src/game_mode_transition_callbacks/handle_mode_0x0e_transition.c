#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_001B33D0();
M2C_UNK func_0026B270();
extern s32 g_mode_runtime_reset_word_004281F0;
extern void dispatch_mode_0x0e_followup();

void handle_mode_0x0e_transition(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(dispatch_mode_0x0e_followup);
        switch (g_mode_runtime_reset_word_004281F0) {
        case 5:
            func_0026B270(g_mode_runtime_reset_word_004281F0);
            break;

        case 15:
            func_001B33D0(0);
            break;
        }
    }
}
