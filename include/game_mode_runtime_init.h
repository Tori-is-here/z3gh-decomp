#ifndef DBZ3_GAME_MODE_RUNTIME_INIT_H
#define DBZ3_GAME_MODE_RUNTIME_INIT_H

#include <stddef.h>
#include <stdint.h>

typedef struct GameModeRuntimeTask {
    uint8_t unknown_00_1b[0x1c];
    void (*callback_1c)(void *task_context);
} GameModeRuntimeTask;

typedef char GameModeRuntimeTask_callback_at_0x1c[
    (offsetof(GameModeRuntimeTask, callback_1c) == 0x1c) ? 1 : -1];

/* Mutable mode and request state. Addresses are bound by the image layout. */
extern volatile uint32_t g_mode_runtime_reset_word_old_004705FC;
extern volatile uint32_t g_mode_runtime_reset_word_old_004705F8;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470600;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470604;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470608;
extern volatile uint32_t g_mode_runtime_reset_word_old_0047060C;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470610;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470614;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470618;
extern volatile uint32_t g_mode_runtime_reset_word_old_0047061C;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470620;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470624;
extern volatile uint32_t g_mode_runtime_reset_word_old_00470628;
extern volatile int32_t g_pending_file_request_count_old_00470798;
void clear_scene_transition_overlay_state(void);
void clear_scene_effect_record_and_run_cleanup_hooks(void);
void initialize_file_request_pools(int32_t reset_categories);
extern volatile float g_frame_interval_old_004703BC;
extern volatile float g_frame_interval_per_sixtieth_old_0051D9AC;
extern volatile float g_frame_interval_copy_old_0051D9A8;
extern volatile GameModeRuntimeTask * volatile g_game_mode_task_old_004705F0;
extern volatile uint32_t g_mode_runtime_scratch_word_old_00511768;
extern volatile uint8_t g_mode_runtime_initializing_flag_old_004B4BB0;
extern volatile int8_t g_mode_runtime_initialized_flag_old_004B4BB1;
extern volatile int8_t g_mode_runtime_transition_parameter_old_004B4BB2;
extern volatile int8_t g_active_game_mode_old_004B4B40;
extern volatile uint8_t g_previous_game_mode_old_004B4B41;
extern volatile int8_t g_mode_runtime_parameter_old_004B4B62;
extern volatile int8_t g_mode_runtime_parameter_old_004B4BE9;

void advance_game_mode_transition_callback(void *task_context);
void initialize_game_mode_runtime(int32_t mode);
void initialize_mode_render_state(void);
void run_game_mode_transition_callback(void *task_context);
void dispatch_game_mode_transition_callback(void *task_context);
void dispatch_scene_mode_0x18_transition_callback(void *task_context);
void dispatch_game_mode_5_transition_callback(void *task_context);
void dispatch_scene_mode_0x18_followup_callback(void *task_context);
void dispatch_game_mode_5_followup_callback(void *task_context);
void advance_scene_mode_runtime_handoff(void *task_context);
void advance_game_mode_runtime_handoff(void *task_context);
void handle_mode_0x19_transition(void *task_context);
void handle_mode_0x17_transition(void *task_context);
void handle_mode_0x0e_transition(void *task_context);
void handle_mode_0x04_transition(void *task_context);
void handle_mode_0x16_transition(void *task_context);
void handle_mode_0x1c_transition(void *task_context);
void handle_mode_0x13_transition(void *task_context);
void handle_mode_0x10_transition(void *task_context);
void handle_mode_0x06_transition(void *task_context);
void dispatch_mode_0x19_followup(void *task_context);
void dispatch_mode_0x17_followup(void *task_context);
void dispatch_mode_0x0e_followup(void *task_context);
void dispatch_mode_0x04_followup(void *task_context);
void dispatch_mode_0x16_followup(void *task_context);
void dispatch_mode_0x1c_followup(void *task_context);
void dispatch_mode_0x13_followup(void *task_context);
void dispatch_mode_0x10_followup(void *task_context);
void dispatch_mode_0x06_followup(void *task_context);
void advance_mode_0x1a_handoff(void *task_context);
void advance_mode_0x17_handoff(void *task_context);
void advance_mode_0x16_handoff(void *task_context);
void advance_mode_0x1c_handoff(void *task_context);
void advance_mode_0x13_handoff(void *task_context);
void advance_mode_0x10_handoff(void *task_context);
void advance_mode_0x0e_handoff(void *task_context);
void advance_mode_0x06_handoff(void *task_context);
void advance_mode_0x04_handoff(void *task_context);
void follow_mode_0x1a_request(void *task_context);
void follow_mode_0x15_request(void *task_context);
void follow_mode_0x14_request(void *task_context);
void follow_mode_0x11_request(void *task_context);
void follow_mode_0x0f_request(void *task_context);
void follow_mode_0x08_request(void *task_context);
void follow_mode_0x07_request(void *task_context);
void tick_mode_0x03_fade(void *task_context);
void follow_mode_0x02_request(void *task_context);
void dispatch_mode_0x1a_followup(void *task_context);
void dispatch_mode_0x15_followup(void *task_context);
void dispatch_mode_0x14_followup(void *task_context);
void dispatch_mode_0x11_followup(void *task_context);
void dispatch_mode_0x0f_followup(void *task_context);
void dispatch_mode_0x08_followup(void *task_context);
void dispatch_mode_0x07_followup(void *task_context);
void finish_mode_0x03_fade(void *task_context);
void finish_mode_0x02_fade(void *task_context);
void advance_mode_0x1a_branch_handoff(void *task_context);
void advance_mode_0x13_from_mode_0x15_handoff(void *task_context);
void advance_mode_0x13_from_mode_0x14_handoff(void *task_context);
void advance_mode_0x12_handoff(void *task_context);
void advance_mode_0x0e_from_mode_0x0f_handoff(void *task_context);
void advance_mode_0x0c_group_handoff(void *task_context);
void advance_mode_0x08_group_handoff(void *task_context);
void follow_mode_0x12_request(void *task_context);
void follow_mode_0x0c_request(void *task_context);
void follow_mode_0x0b_request(void *task_context);
void follow_mode_0x09_request(void *task_context);
void dispatch_mode_0x12_followup(void *task_context);
void dispatch_mode_0x0c_followup(void *task_context);
void dispatch_mode_0x0b_followup(void *task_context);
void dispatch_mode_0x09_followup(void *task_context);
void advance_mode_0x11_handoff(void *task_context);
void advance_mode_0x06_cleanup_handoff(void *task_context);
void advance_mode_0x0b_handoff(void *task_context);
void advance_story_mode_handoff(void *task_context);
void follow_mode_0x0a_request(void *task_context);
void follow_mode_0x0d_request(void *task_context);
void dispatch_mode_0x08_from_mode_0x0a_followup(void *task_context);
void dispatch_mode_0x06_from_mode_0x0d_followup(void *task_context);
void finish_mode_0x06_request(void *task_context);
void finish_mode_0x08_request(void *task_context);
void finish_game_mode_dispatch_after_old_002E8400(void *task_context);
void continue_game_mode_dispatch_after_old_002E21C0(void *task_context);
void continue_game_mode_dispatch_after_old_002E2210(void *task_context);
void finish_game_mode_dispatch_after_old_002EA080(void *task_context);
void continue_game_mode_dispatch_after_old_002E8470(void *task_context);
void continue_game_mode_dispatch_after_old_002E84E0(void *task_context);
void empty_game_mode_transition_hook(void);
extern volatile int16_t g_mode_runtime_value_old_005C9F02;
extern volatile uint32_t g_mode_runtime_word_old_004B4B68;
extern const char g_story_over_tcb_name_old_004696B8[];

/* Static initialization records copied into their runtime working area. */
extern const uint8_t g_mode_runtime_table_source_old_004B4C00[];
extern uint8_t g_mode_runtime_table_copy_old_004E6560[];
extern const uint8_t g_mode_runtime_table_source_old_004B4C80[];
extern uint8_t g_mode_runtime_table_copy_old_004E65E0[];
extern const uint8_t g_mode_runtime_table_source_old_004DFAE0[];
extern uint8_t g_mode_runtime_table_copy_old_00511440[];

#endif
