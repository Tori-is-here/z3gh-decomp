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
    s8 result;
    u8 round;
    s8 side;
    u8 unknown_74;
    s8 next;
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
extern s32 get_audio_route_state(s32);
extern s32 audio_routes_all_report_state_3(s32);
extern void set_audio_route_state(s32, s32);
extern void func_002C84A0(void *, s16);
extern void func_002BEB40(Announcer *);
extern void func_002BF010(Announcer *);
extern void set_resource_translation_context(u8 *, s32);
extern void flush_render_queue_records(void);

typedef struct Pad {
    u16 pressed;
    u8 unknown_02[2];
    u16 repeated;
    u8 unknown_06[0xB2];
} Pad;

extern Pad D_0058664E[];
extern Pad D_00586652[], D_005866B2[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern void func_002BD7D0(s64, s32);
extern void func_002BF5E0(Announcer *);
extern void func_00285860(void);
extern void func_001F3620(s32, s32);
extern void func_001F3600(s32, s32);
extern void cleanup_audio_routes(s32);
extern void func_002C0870();
extern void func_002C06E0();
extern void func_002C0820();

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

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void stop_voice(Announcer *announcer)
{
    announcer->started = 0;
    cleanup_audio_routes(announcer->route);
    func_002C84A0(announcer->scene, -1);
}

void func_002C09A0(Task *task)
{
    Announcer *announcer = task->announcer;

    if (D_0058664E[D_0046A5D6[0]].pressed & 1)
        func_002BD7D0(0x0080004000040000, 3);
    if (D_0058664E[D_0046A5D6[0]].pressed & 0x4000) {
        play_sound(3);
        stop_voice(announcer);
        switch (announcer->round) {
        case 0:
            announcer->result = 4;
            announcer->next = 5;
            announcer->timer = 35.0f;
            announcer->choice = D_0058664E[0].pressed & 0x4000 ? 0 : 2;
            func_002BF5E0(announcer);
            func_00285860();
            task->callback = checked_callback(func_002C0870);
            break;
        case 1:
            announcer->next = 4;
            announcer->timer = 20.0f;
            set_task_callback(task, func_002C06E0);
            break;
        }
    } else if (D_0058664E[D_0046A5D6[0]].pressed & 0x1000) {
        play_sound(5);
        announcer->result = 5;
        announcer->next = 6;
        stop_voice(announcer);
        func_002BF5E0(announcer);
        func_001F3620(5, 0);
        func_001F3600(10, 0);
        task->callback = checked_callback(func_002C0820);
    } else if ((D_00586652[D_0046A5D6[0]].pressed | D_005866B2[D_0046A5D6[0]].pressed) & 0x50) {
        play_sound(2);
        announcer->round = ~announcer->round & 1;
        func_002BEB40(announcer);
        func_002C84A0(announcer->scene, announcer->round + 1);
    }
    update_voice(announcer);
    select_resources(g_mode_reset_word_004284D8->resources, 0x1000);
    func_002BF010(announcer);
    flush_render_queue_records();
}
