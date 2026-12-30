#include "m2c_prelude.h"
#include "task_callback.h"

void func_002EA1C0();

extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern  s32 D_004281F0;
extern  s32 D_004281F4;
extern s8 D_0046A5B0[];
extern s8 D_0046A5B1[];
typedef void (*Callback)(u8 *);
extern void dispatch_game_mode_5_transition_callback(u8 *);

#include "mode_exit.h"
void advance_mode_0x1c_handoff(u8 *arg0)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        D_0046A5B1[0] = 0;
        set_task_callback(arg0, dispatch_game_mode_5_transition_callback);
        func_002EA1C0();
    }
}
