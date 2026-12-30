#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_0029F360();
M2C_UNK func_002A35C0();
extern s32 g_mode_runtime_reset_word_004281F0;
extern void dispatch_mode_0x07_followup();

void follow_mode_0x07_request(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(dispatch_mode_0x07_followup);
        switch (g_mode_runtime_reset_word_004281F0) {
        case 6:
            func_002A35C0(g_mode_runtime_reset_word_004281F0);
            break;

        case 8:
            func_0029F360(g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
