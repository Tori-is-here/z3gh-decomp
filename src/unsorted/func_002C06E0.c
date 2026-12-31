#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Announcer {
    u8 unknown_00[0x54];
    void *scene;
    u8 unknown_58[4];
    f32 step;
    f32 time;
    s32 state;
    s8 started;
    u8 unknown_69[3];
    s32 route;
    u8 phase;
    s8 unknown_71;
    u8 round;
    s8 side;
    u8 unknown_74;
    s8 unknown_75;
    u8 unknown_76;
    s8 choice;
    u8 unknown_78[4];
    f32 timer;
} Announcer;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Announcer *announcer;
} Task;

typedef struct Mode {
    u8 unknown_00[0x10];
    u8 *resources;
} Mode;

extern Mode *g_mode_reset_word_004284D8;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s32 get_audio_route_state(s32);
extern s32 audio_routes_all_report_state_3(s32);
extern void set_audio_route_state(s32, s32);
extern void func_002C84A0(void *, s16);
extern void func_002BEB40(Announcer *);
extern void func_002BF010(Announcer *);
extern void set_resource_translation_context(u8 *, s32);
extern void flush_render_queue_records(void);
extern s8 D_0046A65A[];
extern void func_002BF4C0(Announcer *);
extern void func_002C0620(void);

static inline void select_resources(u8 *data, s32 base)
{
    D_004282F8 = data;
    D_00428300 = base;
    D_004282FC = 0;
    set_resource_translation_context(data, base);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void update_voice(Announcer *announcer)
{
    if (announcer->started == 0 && audio_routes_all_report_state_3(announcer->route) != 0) {
        set_audio_route_state(announcer->route, 0);
        announcer->started = 1;
    }
    if (announcer->phase == 0 && get_audio_route_state(announcer->route) == 5) {
        func_002C84A0(announcer->scene, announcer->round + 1);
        func_002BEB40(announcer);
    }
}

void func_002C06E0(Task *task)
{
    Announcer *announcer = task->announcer;

    update_voice(announcer);
    select_resources(g_mode_reset_word_004284D8->resources, 0x1000);
    func_002BF010(announcer);
    flush_render_queue_records();
    announcer->timer -= D_0042803C;
    if (announcer->timer > 0.0f)
        return;
    announcer->round = 0;
    announcer->side = D_0046A65A[0];
    announcer->timer = 35.0f;
    announcer->unknown_71 = 3;
    announcer->unknown_75 = 8;
    func_002BF4C0(announcer);
    task->callback = checked_callback(func_002C0620);
}
