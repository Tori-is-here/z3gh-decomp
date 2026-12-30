#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

/* Warning: missing "jr $ra" in last block of advance_scene_mode_runtime_handoff (.L001EB4C8). */

M2C_UNK dispatch_scene_runtime_mode();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern void handle_mode_0x17_transition();
extern void handle_mode_0x19_transition();

void advance_scene_mode_runtime_handoff(u8 *arg0)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
        case 23:
            set_task_callback(arg0, handle_mode_0x17_transition);
            break;

        case 25:
            set_task_callback(arg0, handle_mode_0x19_transition);
            break;
        }

        dispatch_scene_runtime_mode();
    }
}
