#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_0026B270();
M2C_UNK dispatch_secondary_scene_runtime_mode();
extern s32 D_004281F0;
extern void dispatch_mode_0x17_followup();

void handle_mode_0x17_transition(u8 *arg0)
{
    if (!leave_mode_if_requested() && D_004281F0 != -1) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(dispatch_mode_0x17_followup);
        switch (D_004281F0) {
        case 24:
            dispatch_secondary_scene_runtime_mode(D_004281F0);
            break;

        case 5:
            func_0026B270(D_004281F0);
            break;
        }
    }
}
