#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_00267FD0();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern s32 D_0046A5DC[];
extern void follow_mode_0x02_request();
extern void tick_mode_0x03_fade();

void advance_mode_0x04_handoff(u8 *arg0)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
        case 2:
            *D_0046A5DC = 0x2BC;
            set_task_callback(arg0, follow_mode_0x02_request);
            break;

        case 3:
            *D_0046A5DC = 0x76C;
            set_task_callback(arg0, tick_mode_0x03_fade);
            break;
        }

        func_00267FD0();
    }
}
