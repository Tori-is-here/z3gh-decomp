#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct SaveHeader {
    s32 unknown_00[32];
} SaveHeader;

typedef struct SaveSlots {
    s128 unknown_00000[0x2AE6];
} SaveSlots;

typedef struct Progress {
    s64 characters;
    s32 modes, unknown_0C;
    s8 unknown_10;
    s8 unknown_11[0x28];
    s8 unknown_39[0x260];
} Progress;

extern s32 D_004281FC;
extern s32 D_00428200;
extern s32 D_00428204;
extern s32 D_00428208;
extern s32 D_0042820C;
extern s32 D_00428210;
extern s32 D_00428214;
extern s32 D_00428218;
extern u8 *D_004281E0;
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s32 D_004281F4, D_004281F8;
extern f32 D_0042803C;
extern s32 g_closing_file_count;
extern s8 D_0046A5B0[], D_0046A5B1[], D_0046A5D5[], D_0046A624[], D_0046A625[], D_0046A659[];
extern u8 D_0046A680[], D_0049C020[];
extern SaveSlots D_0046A700, D_0049C0A0;
extern Progress D_00495560, D_004C6F00;
extern s32 D_004C722C[];
extern f32 D_004D3468[], D_004D346C[];
extern void allocate_render_graph_pools(s32, s32, s32, s32);
extern s32 call_sif_rpc_operation_0x14(s32);
extern s32 call_sif_rpc_operation_0x21(s32);
extern void cleanup_audio_routes(s32);
extern void clear_mode_runtime_pair_00470824_00289E30(void);
extern void clear_mode_runtime_pair_0047097c_003129D0(void);
extern void clear_mode_runtime_pair_and_scene_task(void);
extern void clear_mode_runtime_word_00267FC0(void);
extern void clear_mode_runtime_word_0026CF90(void);
extern void clear_mode_runtime_word_00289190(void);
extern void clear_mode_runtime_word_002966F0(void);
extern void clear_mode_runtime_word_002A0CD0(void);
extern void clear_mode_runtime_word_002A3480(void);
extern void clear_mode_runtime_word_002BD6F0(void);
extern void clear_mode_runtime_word_002C5520(void);
extern void clear_mode_runtime_word_002CC290(void);
extern void clear_mode_runtime_word_002EA1B0(void);
extern void clear_mode_runtime_word_002EB990(void);
extern void clear_mode_runtime_word_002ED7C0(void);
extern void clear_mode_runtime_word_002F2390(void);
extern void clear_mode_runtime_word_002F43C0(void);
extern void clear_mode_runtime_word_00312D60(void);
extern void clear_mode_runtime_word_0031B060(void);
extern void clear_scene_effect_record_and_run_cleanup_hooks(void);
extern void clear_scene_transition_overlay_state(void);
extern void destroy_tcb_callback_slot_pool(void);
extern void empty_mode_runtime_hook_0031C830(void);
extern s32 func_00145150(s32, s32, s32);
extern void func_00148290(void);
extern void func_001B2E40(void);
extern s32 func_0020C8A0(void);
extern void func_00268080(s16);
extern void func_00268140(void);
extern void func_0026B0B0(void);
extern void func_0026B150(s8, s8);
extern void func_0026B270(void);
extern void func_002724B0(void);
extern void func_00285650(void);
extern void func_00294330(void);
extern void func_0029F1D0(void);
extern void func_002B0530(void);
extern void func_002F2410(void);
extern void func_002F2480(void);
extern void func_002F3610(void);
extern void func_00300280(void);
extern void func_003106B0(void);
extern void func_0031D230(s32);
extern void func_00320990(s32);
extern void initialize_character_motion_scale_tables(void);
extern void initialize_file_request_pools(s32);
extern void initialize_mode_render_state(void);
extern void initialize_mode_runtime_and_clear_word_002F6AA0(void);
extern void initialize_pool_boundaries(void);
extern void initialize_tcb_callback_slot_pool(s32, s32, s32, s32, s32, s32, s32);
extern void initialize_transform_record_pool(void);
extern void reset_audio_routes(void);
extern void reset_fade_controller(void);
extern void reset_sofdec_playback_slots(void);
extern void retire_tcb_records_by_priority(u32, u32, s32);
extern void retire_tcb_records_for_active_callback_slots(void);
extern void set_mode_runtime_word_0047010c_minus_one_and_clear_002C1280(void);
extern void update_file_service(void);
extern void continue_game_mode_dispatch_after_001F1A10();
extern void dispatch_game_mode_5_transition_callback();
extern void handle_mode_0x04_transition();

static inline void start_mode(s32 mode, TaskCallback callback)
{
    D_0046A5B0[0] = mode;
    D_0046A5B1[0] = 0;
    D_004C722C[0] = 0;
    set_task_callback(D_004281E0, callback);
}

void initialize_game_mode_runtime(s32 mode)
{
    clear_mode_runtime_word_002F43C0();
    D_004281FC = 0;
    D_00428200 = 0;
    D_00428204 = 0;
    clear_mode_runtime_word_002F2390();
    clear_mode_runtime_word_002BD6F0();
    clear_mode_runtime_word_00267FC0();
    func_0026B0B0();
    clear_mode_runtime_word_0026CF90();
    func_00285650();
    set_mode_runtime_word_0047010c_minus_one_and_clear_002C1280();
    clear_scene_effect_record_and_run_cleanup_hooks();
    clear_mode_runtime_word_00312D60();
    empty_mode_runtime_hook_0031C830();
    D_00428218 = 0;
    initialize_mode_runtime_and_clear_word_002F6AA0();
    clear_mode_runtime_word_002A3480();
    func_0029F1D0();
    clear_mode_runtime_word_002A0CD0();
    clear_mode_runtime_word_002966F0();
    clear_mode_runtime_word_002C5520();
    D_00428208 = 0;
    D_0042820C = 0;
    D_00428210 = 0;
    clear_mode_runtime_word_0031B060();
    clear_mode_runtime_word_002EA1B0();
    clear_scene_transition_overlay_state();
    func_002724B0();
    clear_mode_runtime_word_002CC290();
    func_003106B0();
    D_00428214 = 0;
    func_00300280();
    func_002F3610();
    clear_mode_runtime_word_002EB990();
    clear_mode_runtime_pair_and_scene_task();
    clear_mode_runtime_word_00289190();
    clear_mode_runtime_pair_00470824_00289E30();
    clear_mode_runtime_word_002ED7C0();
    initialize_character_motion_scale_tables();
    func_001B2E40();
    func_002B0530();
    clear_mode_runtime_pair_0047097c_003129D0();
    *(SaveHeader *)D_0049C020 = *(SaveHeader *)D_0046A680;
    D_0049C0A0 = D_0046A700;
    D_004C6F00 = D_00495560;
    reset_sofdec_playback_slots();
    func_00320990(0);
    func_00320990(1);
    cleanup_audio_routes(-1);
    call_sif_rpc_operation_0x14(0);
    func_00145150(0, -1, 1);
    call_sif_rpc_operation_0x21(-1);
    reset_audio_routes();
    retire_tcb_records_for_active_callback_slots();
    retire_tcb_records_by_priority(0x1000, 0xEFFF, 0);
    func_0031D230(0);
    initialize_file_request_pools(0);
    func_00294330();
    while (g_closing_file_count > 0) {
        update_file_service();
        func_00148290();
    }
    destroy_tcb_callback_slot_pool();
    initialize_pool_boundaries();
    initialize_transform_record_pool();
    initialize_mode_render_state();
    initialize_tcb_callback_slot_pool(2, 0x20, 0x80, 0x80, 0x80, 0x100, 1);
    func_0020C8A0();
    D_004D3468[0] = D_0042803C;
    D_004D346C[0] = D_0042803C / 60.0f;
    allocate_render_graph_pools(0x200, 0x200, 0x20, 0x200);
    reset_fade_controller();
    g_mode_runtime_reset_word_004281F0 = -1;
    D_004281F4 = -1;
    D_0046A625[0] = 0;
    D_004281F8 = 0;
    D_0046A624[0] = 0;
    g_fade_ready_004281EC = 0;
    switch (mode) {
    case 1:
        D_0046A624[0] = 0;
        func_002F2480();
        D_0046A624[0] = 0;
        func_002F2410();
        start_mode(1, continue_game_mode_dispatch_after_001F1A10);
        break;
    case 4:
        D_0046A624[0] = 0;
        func_00268140();
        D_0046A624[0] = 0;
        func_00268080(D_004281F8);
        start_mode(4, handle_mode_0x04_transition);
        break;
    case 5:
        D_0046A624[0] = 1;
        func_0026B270();
        D_0046A624[0] = 0;
        func_0026B150(D_0046A5D5[0], D_0046A659[0]);
        start_mode(5, dispatch_game_mode_5_transition_callback);
        break;
    }
}
