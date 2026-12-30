#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK retire_tcb_record();
extern s32 g_scene_runtime_mode_task_004284FC;

void cleanup_scene_runtime_mode_task(void)
{
    u8 *temp_a0;
    s32 var_s0;
    u8 *part;
    part = (u8 *)(g_scene_runtime_mode_task_004284FC + 0x30);
    for (var_s0 = 0; var_s0 < 3; var_s0 += 1) {
        temp_a0 = (u8 *)(*((s32 *)(part + var_s0 * 4)));
        if (temp_a0 != 0) {
            release_file_request(*((s32 *)(part + var_s0 * 4)), 0);
        }
    }

    retire_tcb_record(g_scene_runtime_mode_task_004284FC);
    g_scene_runtime_mode_task_004284FC = 0;
}
