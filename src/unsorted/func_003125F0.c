#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Scene {
    void *task;
    s32 unknown_04;
    f32 time;
} Scene;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

extern Scene *g_mode_reset_word_0042855C;
extern Pad D_0058664E[];
extern s8 D_0046A5D6[];
extern const char D_004274D8[];
extern f32 func_002B7BA0(void);
extern void func_0012E450(f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern s32 call_sif_rpc_operation_0x14(s32);
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern void cleanup_audio_routes(s32);
extern void *register_tcb(void (*)(), s32, s32, s32, s32, const char *);
extern void func_00311A20();
extern void func_003120F0();
extern void func_00312450();

static inline void play_line(s32 line)
{
    func_0012E450(1.0f);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, line, 0);
}

static inline void check_skip(void)
{
    Scene *scene = g_mode_reset_word_0042855C;

    if (D_0058664E[D_0046A5D6[0]].buttons & 8 ||
        !(scene->time < 1650.0f) && audio_routes_all_report_state_0_or_5(1) != 0) {
        D_0058664E[D_0046A5D6[0]].buttons = 0;
        call_sif_rpc_operation_0x14(0);
        cleanup_audio_routes(1);
        set_task_callback(scene->task, func_003120F0);
        scene->time = 1100.0f;
        register_tcb(func_00311A20, 0, 0x5000, 0x4000, 2, D_004274D8);
    }
}

void func_003125F0(void *task)
{
    Scene *scene = g_mode_reset_word_0042855C;
    s32 buttons = D_0058664E[D_0046A5D6[0]].buttons;

    scene->time += func_002B7BA0();
    if (!(scene->time < 1100.0f)) {
        play_line(0x21057);
        set_task_callback(task, func_00312450);
    }
    if (buttons & 8) {
        D_0058664E[D_0046A5D6[0]].buttons = 0;
        scene->time = 1100.0f;
        play_line(0x21057);
        call_sif_rpc_operation_0x14(0);
        set_task_callback(task, func_00312450);
    }
    check_skip();
}
