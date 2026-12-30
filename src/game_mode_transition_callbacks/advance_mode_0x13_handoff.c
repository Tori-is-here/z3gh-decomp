#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

/* Warning: missing "jr $ra" in last block of advance_mode_0x13_handoff (.L001EC240). */

M2C_UNK func_002C1290();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern s8 D_0046A5B1[];
extern void dispatch_game_mode_5_transition_callback();
extern void follow_mode_0x14_request();
extern void follow_mode_0x15_request();

void advance_mode_0x13_handoff(u8 *arg0)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
        case 5:
            *D_0046A5B1 = 0;
            set_task_callback(arg0, dispatch_game_mode_5_transition_callback);
            break;

        case 20:
            set_task_callback(arg0, follow_mode_0x14_request);
            break;

        case 21:
            set_task_callback(arg0, follow_mode_0x15_request);
            break;
        }

        func_002C1290();
    }
}
