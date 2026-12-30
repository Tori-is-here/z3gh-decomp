#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

/* Warning: missing "jr $ra" in last block of advance_game_mode_transition_callback (.L001EAD00). */

M2C_UNK empty_game_mode_transition_hook();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern s8 D_0046A5B1[];
extern void dispatch_game_mode_5_transition_callback();
extern void dispatch_scene_mode_0x18_transition_callback();

void advance_game_mode_transition_callback(u8 *arg0)
{
    M2C_UNK *var_v0;
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
        case 24:
            if (&dispatch_scene_mode_0x18_transition_callback == 0) {
                var_v0 = 0;
            } else {
                var_v0 = &dispatch_scene_mode_0x18_transition_callback;
            }
            *((M2C_UNK **)(arg0 + 0x1C)) = var_v0;
            break;

        case 5:
            *D_0046A5B1 = 0;
            set_task_callback(arg0, dispatch_game_mode_5_transition_callback);
            break;
        }

        empty_game_mode_transition_hook();
    }
}
