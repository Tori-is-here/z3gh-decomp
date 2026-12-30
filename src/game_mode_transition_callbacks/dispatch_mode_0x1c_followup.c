#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_0026B150();
extern s32 g_fade_ready_004281EC;
extern s8 D_0046A5D5[];
extern s8 D_0046A659[];
extern void advance_mode_0x1c_handoff();

void dispatch_mode_0x1c_followup(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(advance_mode_0x1c_handoff);
        *D_0046A624 = 0;
        func_0026B150(*D_0046A5D5, *D_0046A659);
    }
}
