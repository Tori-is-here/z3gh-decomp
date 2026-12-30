#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_0029F360();
extern s32 g_mode_runtime_reset_word_004281F0;
extern void dispatch_mode_0x08_from_mode_0x0a_followup();

void follow_mode_0x0a_request(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        *((TaskCallback *)(arg0 + 0x1C)) = checked_callback(dispatch_mode_0x08_from_mode_0x0a_followup);
        switch (g_mode_runtime_reset_word_004281F0) {
        case 8:
            func_0029F360(g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
