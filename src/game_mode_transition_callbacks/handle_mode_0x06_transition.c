#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_0026B270();
M2C_UNK func_0029F360();
M2C_UNK func_002F6C50();
extern s32 g_mode_runtime_reset_word_004281F0;
extern void dispatch_mode_0x06_followup();

void handle_mode_0x06_transition(void *task_context)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        M2C_FIELD(task_context, TaskCallback *, 0x1C) = checked_callback(dispatch_mode_0x06_followup);
        switch (g_mode_runtime_reset_word_004281F0) {
        case 5:
            func_0026B270(g_mode_runtime_reset_word_004281F0);
            break;

        case 7:
            func_002F6C50(g_mode_runtime_reset_word_004281F0);
            break;

        case 8:
            func_0029F360(g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
