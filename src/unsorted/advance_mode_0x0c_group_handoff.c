#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_0029F210();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern void follow_mode_0x09_request();
extern void follow_mode_0x0b_request();
extern void follow_mode_0x0c_request();
extern void handle_mode_0x06_transition();

void advance_mode_0x0c_group_handoff(u8 *arg0)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
        case 6:
            set_task_callback(arg0, handle_mode_0x06_transition);
            break;

        case 9:
            set_task_callback(arg0, follow_mode_0x09_request);
            break;

        case 11:
            set_task_callback(arg0, follow_mode_0x0b_request);
            break;

        case 12:
            set_task_callback(arg0, follow_mode_0x0c_request);
            break;
        }

        func_0029F210();
    }
}
