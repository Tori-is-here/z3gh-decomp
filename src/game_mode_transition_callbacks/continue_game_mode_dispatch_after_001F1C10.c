#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_002F2410();
extern s32 g_fade_ready_004281EC;
extern void finish_game_mode_dispatch_after_001F1B00();

void continue_game_mode_dispatch_after_001F1C10(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(finish_game_mode_dispatch_after_001F1B00);
        *D_0046A624 = 0;
        func_002F2410();
    }
}
