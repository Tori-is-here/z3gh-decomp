#include "m2c_prelude.h"
#include "task_callback.h"
#include "mode_exit.h"

M2C_UNK func_001B30D0();
M2C_UNK queue_scene_effect_resource_pair();
extern s32 g_mode_runtime_reset_word_004281F0;
extern M2C_UNK D_0057E670[];
extern void dispatch_scene_mode_0x18_followup_callback();

void dispatch_scene_mode_0x18_transition_callback(u8 *arg0)
{
    if (!leave_mode_if_requested() && g_mode_runtime_reset_word_004281F0 != -1) {
        M2C_FIELD(arg0, TaskCallback *, 0x1C) = checked_callback(dispatch_scene_mode_0x18_followup_callback);
        switch (g_mode_runtime_reset_word_004281F0) {
        case 23:
            queue_scene_effect_resource_pair(g_mode_runtime_reset_word_004281F0);
            break;

        case 25:
            func_001B30D0(D_0057E670, 0);
            break;
        }
    }
}
