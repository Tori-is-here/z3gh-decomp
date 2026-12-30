#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

extern s32 g_mode_runtime_reset_word_004281F0;
extern void finish_mode_0x02_fade();

void follow_mode_0x02_request(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(finish_mode_0x02_fade);
    }
}
