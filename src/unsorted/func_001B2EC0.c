#include "m2c_prelude.h"

M2C_UNK func_001AA470();
M2C_UNK func_001AA4E0();
M2C_UNK FUN_old_001E9D10();
M2C_UNK func_001EA6B0();
M2C_UNK func_001EA760();
M2C_UNK func_00217EE0();
M2C_UNK func_00217F20();
M2C_UNK func_0021F000();
M2C_UNK func_0021F2F0();
M2C_UNK func_002D4890();
M2C_UNK func_002D49B0();
M2C_UNK clear_scene_resource_context();
M2C_UNK dispatch_character_action_callback();
M2C_UNK initialize_shared_render_vector_state();
M2C_UNK memset_00125858();
M2C_UNK prepare_dual_context_records();
M2C_UNK release_active_character_render_component_requests();
M2C_UNK release_character_light_scene_owners();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK reset_character_audio_resource_requests();
M2C_UNK reset_character_audio_route_gains();
M2C_UNK retire_background_render_tasks();
M2C_UNK retire_character_audio_stop_check_task();
M2C_UNK retire_lighting_main_task_records();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK set_gs_display_output_option();
M2C_UNK teardown_character_render_records();
M2C_UNK thunk_FUN_001EA280();
M2C_UNK thunk_FUN_001EA2A0();
extern u8 *D_00428160;
extern M2C_UNK D_0044AF10[];

void func_001B2EC0(void)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s8 *new_var;
    s32 *new_var4;
    u8 *temp_s0;
    s8 *new_var3;
    if (D_00428160 != 0) {
        dispatch_character_action_callback(4, 0);
        teardown_character_render_records();
        func_001AA4E0();
        retire_lighting_main_task_records();
        retire_background_render_tasks();
        func_0021F000();
        func_001EA760();
        retire_character_audio_stop_check_task();
        func_00217F20();
        thunk_FUN_001EA2A0();
        func_002D49B0();
        retire_tcb_records_by_masks(0x20, 0x80000000, 1);
        release_active_character_render_component_requests();
        func_001AA470();
        release_character_light_scene_owners();
        clear_scene_resource_context();
        func_0021F2F0();
        func_001EA6B0();
        func_00217EE0();
        thunk_FUN_001EA280();
        func_002D4890();
        temp_s0 = D_00428160 + 0x810;
        new_var3 = temp_s0;
        new_var4 = D_00428160 + 0x810;
        if (*new_var4 != 0) {
            release_file_work_reference(*((s32 *)(temp_s0 + 0x1C)));
            *((s32 *)(new_var3 + 0x1C)) = 0;
            *new_var4 = 0;
        } else {
            temp_a0 = *((s32 *)(new_var3 + 0x1C));
            if (temp_a0 != 0) {
                release_file_request(temp_a0, 0);
                *((s32 *)(new_var3 + 0x1C)) = 0;
            }
        }
        new_var = D_00428160;
        if (*((s32 *)(new_var + 0x8AE0)) != 0) {
            release_file_work_reference(*((s32 *)(new_var + 0x8AE4)));
            *((s32 *)(new_var + 0x8AE4)) = 0;
            *((s32 *)(new_var + 0x8AE0)) = 0;
        } else {
            temp_a0_2 = *((s32 *)(new_var + 0x8AE4));
            if (temp_a0_2 != 0) {
                release_file_request(temp_a0_2, 0);
                *((s32 *)(new_var + 0x8AE4)) = 0;
            }
        }
        initialize_shared_render_vector_state();
        reset_character_audio_resource_requests(1);
        reset_character_audio_route_gains(1);
        prepare_dual_context_records(2);
        memset_00125858(D_0044AF10, 0, 0x8B00);
        D_00428160 = 0;
        set_gs_display_output_option(1);
    }
}
