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
    u8 choice;
    u8 count;
    u8 unknown_74;
    s8 mode;
    u8 unknown_76[6];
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
extern s32 g_mode_reset_word_00427D14;
extern s16 D_0057E7F2[];
extern s8 D_0046A5D6[];
extern u16 D_0058664E[][0x5C], D_00586652[][0x5C], D_005866B2[][0x5C];
extern f32 D_004960D0[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern s32 get_audio_route_state(s32);
extern s32 audio_routes_all_report_state_3(s32);
extern void set_audio_route_state(s32, s32);
extern void cleanup_audio_routes(s32);
extern void func_002BD7D0(u64, u8);
extern void func_002C84A0(void *, s16);
extern void func_002BEB40(Announcer *);
extern void func_002BF010(Announcer *);
extern void set_resource_translation_context(u8 *, s32);
extern void flush_render_queue_records(void);
extern void func_002BFF90();
extern void func_002C0120();

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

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
        func_002C84A0(announcer->scene, announcer->choice + 1);
        func_002BEB40(announcer);
    }
}

static inline void move_choice(Announcer *announcer, s32 buttons)
{
    s32 previous;
    if (!(buttons & 0xF0) || announcer->count <= 1)
        return;
    previous = announcer->choice;
    if (buttons & 0x10) {
        if (announcer->choice == 0)
            announcer->choice = announcer->count - 1;
        else
            announcer->choice = previous - 1;
    } else if (buttons & 0x40) {
        if (previous == announcer->count - 1)
            announcer->choice = 0;
        else
            announcer->choice++;
    } else if (announcer->count >= 6 && (buttons & 0xA0)) {
        if (previous < 6) {
            announcer->choice += 6;
            if (announcer->choice > announcer->count - 1)
                announcer->choice = announcer->count - 1;
        } else {
            announcer->choice -= 6;
        }
    }
    if (previous != announcer->choice) {
        play_sound(2);
        func_002BEB40(announcer);
        func_002C84A0(announcer->scene, announcer->choice + 3);
    }
}

void func_002C0250(Task *task)
{
    Announcer *announcer = task->announcer;
    u16 pressed;
    if (D_0058664E[D_0046A5D6[0]][0] & 1)
        func_002BD7D0(0x0004004100000000, 3);
    pressed = D_0058664E[D_0046A5D6[0]][0];
    if (pressed & 0x4000) {
        play_sound(3);
        announcer->mode = 10;
        D_0057E7F2[0] = announcer->choice;
        g_mode_reset_word_00427D14 = announcer->choice;
        announcer->timer = 20.0f;
        announcer->started = 0;
        cleanup_audio_routes(announcer->route);
        set_task_callback(task, func_002C0120);
    } else if (pressed & 0x1000) {
        play_sound(5);
        announcer->mode = 11;
        announcer->timer = 20.0f;
        announcer->started = 0;
        cleanup_audio_routes(announcer->route);
        set_task_callback(task, func_002BFF90);
    } else {
        move_choice(announcer, D_00586652[D_0046A5D6[0]][0] | D_005866B2[D_0046A5D6[0]][0]);
    }
    update_voice(announcer);
    select_resources(g_mode_reset_word_004284D8->resources, 0x1000);
    func_002BF010(announcer);
    flush_render_queue_records();
}
