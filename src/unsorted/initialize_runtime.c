#include "m2c_prelude.h"

typedef struct DisplaySettings {
    s8 unknown_00, unknown_01, unknown_02, unknown_03, unknown_04, unknown_05;
    s16 unknown_06, unknown_08, unknown_0A, unknown_0C, unknown_0E;
    s32 unknown_10;
    s16 unknown_14, unknown_16;
    s32 unknown_18, unknown_1C;
    s8 unknown_20, unknown_21, unknown_22, unknown_23, unknown_24;
    s16 unknown_26, unknown_28;
} DisplaySettings;

typedef struct Quad {
    f32 x, y, z, w;
} Quad;

typedef struct Route {
    s16 bank, count;
} Route;

typedef struct Routes {
    Route routes[5];
} Routes;

extern const DisplaySettings D_003B7300[];
extern const Quad D_003B7330[];
extern const u8 D_003B7340[];
extern const s8 D_00427860[];
extern const char D_00416D10[], D_00416E10[], D_00416E30[], D_00416E50[], D_00416E70[], D_00416E80[],
    D_00416EA0[], D_00416EC0[], D_00416EE0[], D_00416EF0[], D_00416F10[], D_00416F30[], D_00416F50[],
    D_00416F70[], D_00416F90[], D_00416FB0[], D_00416FD0[], D_00416FF0[], D_00417010[], D_00417030[],
    D_00417050[], D_00417070[], D_00417090[], D_004170B0[], D_004170D0[], D_004170F0[], D_00417110[],
    D_00417130[], D_00417150[], D_00417170[], D_00417190[], D_004171B0[], D_004171D0[], D_004171D8[],
    D_004171E0[], D_004171E8[], D_004171F0[], D_004171F8[];
extern void func_001A6DD0(void), func_001A6BF0(void), func_001A6A40(void), func_001A69E0(void);
extern void func_001A6980(void), func_001A6970(void), func_001A6950(void);
extern void relocate_resource_graph(void), relocate_resource_header_contents(void), func_001A7790(void);
extern void func_0020C750(void), func_0021C0B0(void), func_002D8AE0(void), func_00148840(void);
extern void (*D_00434720[])(void), (*D_00434738[])(void), (*D_0043473C[])(void), (*D_00434730[])(void);
extern void (*D_00434734[])(void), (*D_00434728[])(void), (*D_0043472C[])(void);
extern void func_00148870(void);
extern void func_0010D820(s32);
extern s32 printf_00126A60(const char *, ...);
extern void func_00118E78(s32);
extern s32 func_00113990(const char *);
extern s32 func_00113940(void);
extern void func_00112510(void);
extern void configure_sif_rpc_user_handler_table(void);
extern void func_00119A50(s32);
extern void func_0010F380(void);
extern void func_00119378(s32);
extern s32 func_00113460(const char *, s32, const char *);
extern void initialize_gs_display_output(DisplaySettings *);
extern void set_gs_overlay_level(f32);
extern void initialize_file_service(s32, s32, s32, const char *, s32, s32, s32, Quad *);
extern void initialize_audio_routes(s32, s32, Routes *);
extern void initialize_sound_rpc_transfer(void);
extern void func_003218C0(s32);
extern void func_0031F270(void);
extern void func_00320720(void);
extern void initialize_ee_dma_queues(u32, s32);
extern void prepare_dual_context_records(s32);
extern void *calloc_001248A0(u32, u32);
extern void initialize_render_packet_arena(void *, u32);
extern void func_0012F560(void);
extern void initialize_vu_matrix_state_stack(void);
extern void initialize_identity_matrix(void *);
extern s32 queue_gs_frame_state_packet(void);
extern void set_render_control_flag_0x80(s32);
extern void fill_default_view_projection_parameters(f32 *);
extern void configure_view_projection_state(f32 *, f32, f32);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void queue_gs_scissor_rect(const f32 *, u32);
extern void set_render_context_mode(s32);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void func_00158B98(s32);
extern void func_00142F40(void);
extern void initialize_transform_record_pool(void);
extern void initialize_tcb_list(s32, s32);
extern void set_tcb_context_words(const char *, s32);
extern void *malloc_00124AD0(u32);
extern void free_00124B28(void *);
extern void initialize_main_memory_pool(u32);
extern void initialize_animation_event_subscription_registry(void);
extern s32 register_format_dispatch_handler(const char *, void (*)(void));
extern void func_001B25A0(void);
extern void func_002AFE30(void);
extern void func_001F3650(s32, s32);
extern void func_00101190(void (*)(void));

static inline void load_module(const char *path, const char *message)
{
    if (func_00113460(path, 0, NULL) < 0) {
        do {
            printf_00126A60(message);
        } while (func_00113460(path, 0, NULL) < 0);
    }
}

void initialize_runtime(s32 argc, s32 argv)
{
    DisplaySettings settings;
    Quad quad;
    Routes routes;
    f32 view[24];
    u32 size;
    void *memory;

    func_00148870();
    func_0010D820(0);
    printf_00126A60(D_00416E10);
    func_00118E78(0);
    printf_00126A60(D_00416E30);
    while (!func_00113990(D_00416E50)) {
    }
    while (!func_00113940()) {
    }
    func_0010D820(0);
    func_00112510();
    configure_sif_rpc_user_handler_table();
    printf_00126A60(D_00416E10);
    func_00118E78(0);
    printf_00126A60(D_00416E70);
    func_00119A50(2);
    func_0010F380();
    func_00119378(0);
    load_module(D_00416E80, D_00417030);
    {
        settings.unknown_00 = D_003B7300[0].unknown_00;
        settings.unknown_01 = D_003B7300[0].unknown_01;
        settings.unknown_02 = D_003B7300[0].unknown_02;
        settings.unknown_03 = D_003B7300[0].unknown_03;
        settings.unknown_04 = D_003B7300[0].unknown_04;
        settings.unknown_05 = D_003B7300[0].unknown_05;
        settings.unknown_06 = D_003B7300[0].unknown_06;
        settings.unknown_08 = D_003B7300[0].unknown_08;
        settings.unknown_0A = D_003B7300[0].unknown_0A;
        settings.unknown_0C = D_003B7300[0].unknown_0C;
        settings.unknown_0E = D_003B7300[0].unknown_0E;
        settings.unknown_10 = D_003B7300[0].unknown_10;
        settings.unknown_14 = D_003B7300[0].unknown_14;
        settings.unknown_16 = D_003B7300[0].unknown_16;
        settings.unknown_18 = D_003B7300[0].unknown_18;
        settings.unknown_1C = D_003B7300[0].unknown_1C;
        settings.unknown_20 = D_003B7300[0].unknown_20;
        settings.unknown_21 = D_003B7300[0].unknown_21;
        settings.unknown_22 = D_003B7300[0].unknown_22;
        settings.unknown_23 = D_003B7300[0].unknown_23;
        settings.unknown_24 = D_003B7300[0].unknown_24;
        settings.unknown_26 = D_003B7300[0].unknown_26;
        settings.unknown_28 = D_003B7300[0].unknown_28;

        initialize_gs_display_output(&settings);
    }
    set_gs_overlay_level(1.0f);
    load_module(D_00416EA0, D_00417050);
    load_module(D_00416EC0, D_00417070);
    {
        quad = D_003B7330[0];
        initialize_file_service(argc, argv, 4, D_00416EE0, 0x80, 0x80, 4, &quad);
    }
    {
        routes = *(const Routes *)D_003B7340;
        initialize_audio_routes(5, 5, &routes);
    }
    load_module(D_00416EF0, D_00417090);
    load_module(D_00416F10, D_004170B0);
    load_module(D_00416F30, D_004170D0);
    load_module(D_00416F50, D_004170F0);
    load_module(D_00416F70, D_00417110);
    load_module(D_00416F90, D_00417130);
    initialize_sound_rpc_transfer();
    if (D_00427860[0] != 0) {
        load_module(D_00416FB0, D_00417150);
        func_003218C0(15);
    }
    load_module(D_00416FD0, D_00417170);
    load_module(D_00416FF0, D_00417190);
    func_0031F270();
    load_module(D_00417010, D_004171B0);
    func_00320720();
    initialize_ee_dma_queues(0x200, 1);
    prepare_dual_context_records(2);
    initialize_render_packet_arena(calloc_001248A0(0x40, 0x100000), 0x100000);
    func_0012F560();
    initialize_vu_matrix_state_stack();
    initialize_identity_matrix(NULL);
    queue_gs_frame_state_packet();
    set_render_control_flag_0x80(0);
    fill_default_view_projection_parameters(view);
    configure_view_projection_state(view, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
    queue_gs_scissor_rect(NULL, 0);
    set_render_context_mode(1);
    set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    func_00158B98(0);
    func_00142F40();
    initialize_transform_record_pool();
    initialize_tcb_list(0x100, 0x40);
    set_tcb_context_words(D_00416D10, 14);
    size = 0x2000000;
    for (;;) {
        memory = malloc_00124AD0(size);
        if (memory != NULL) {
            break;
        }
        size -= 0x400;
    }
    free_00124B28(memory);
    initialize_main_memory_pool(size);
    D_00434720[0] = func_001A6DD0;
    D_00434738[0] = func_001A6BF0;
    D_0043473C[0] = func_001A6A40;
    D_00434730[0] = func_001A69E0;
    D_00434734[0] = func_001A6980;
    D_00434728[0] = func_001A6970;
    D_0043472C[0] = func_001A6950;
    initialize_animation_event_subscription_registry();
    register_format_dispatch_handler(D_004171D0, relocate_resource_graph);
    register_format_dispatch_handler(D_004171D8, relocate_resource_header_contents);
    register_format_dispatch_handler(D_004171E0, func_001A7790);
    register_format_dispatch_handler(D_004171E8, func_0020C750);
    register_format_dispatch_handler(D_004171F0, func_0021C0B0);
    register_format_dispatch_handler(D_004171F8, func_002D8AE0);
    func_001B25A0();
    func_002AFE30();
    func_001F3650(argc, argv);
    func_00101190(func_00148840);
}
