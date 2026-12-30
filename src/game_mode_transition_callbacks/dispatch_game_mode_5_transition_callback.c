#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_00268140();
M2C_UNK func_0026D1F0();
M2C_UNK func_00272670();
M2C_UNK func_002A35C0();
M2C_UNK func_002C1460();
M2C_UNK func_002CC5B0();
M2C_UNK func_002EAD70();
M2C_UNK queue_scene_effect_resource_pair();
extern s32 D_004281F0;
extern void dispatch_game_mode_5_followup_callback();

void dispatch_game_mode_5_transition_callback(u8 *arg0)
{
    if (!leave_mode_if_requested() && D_004281F0 != -1) {
        set_task_callback(arg0, dispatch_game_mode_5_followup_callback);
        switch (D_004281F0) {
        case 6:
            func_002A35C0(D_004281F0);
            break;

        case 16:
            func_002CC5B0(D_004281F0);
            break;

        case 19:
            func_002C1460(D_004281F0);
            break;

        case 28:
            func_002EAD70(D_004281F0);
            break;

        case 22:
            func_00272670(D_004281F0);
            break;

        case 4:
            func_00268140(D_004281F0);
            break;

        case 14:
            func_0026D1F0(D_004281F0);
            break;

        case 23:
            queue_scene_effect_resource_pair(D_004281F0);
            break;
        }
    }
}
