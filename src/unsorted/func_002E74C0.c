#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
} Task;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Settings {
    u8 unknown_00[0x34];
    f32 volumes[3];
} Settings;

typedef struct Scene {
    u8 unknown_000[0x348];
    Task *task;
    u8 unknown_34C[0x1C];
    void *actor;
    u8 unknown_36C[4];
    TaskCallback leave;
    u8 unknown_374[4];
    TaskCallback update;
    u8 unknown_37C[0xC];
    TaskCallback draw;
    u8 unknown_38C[0x28];
    s32 counters[3];
    u8 unknown_3C0[0x74];
    s32 music;
    s32 sound;
} Scene;

typedef struct Voice {
    u8 unknown_00[0x10];
    Task *task;
    u8 unknown_14[0x24];
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Voice;

extern Scene *g_mode_reset_word_00428500;
extern Voice *D_00428504;
extern u8 D_00496098[];
extern s32 func_002E7310(void);
extern void func_001F3620(s32, s32), func_001F3600(s32, s32);
extern void cleanup_audio_routes(s32);
extern void func_002C8490(void *, Vector *);
extern void func_002C84A0(void *, s64);
extern void func_002ED840(s32, s32, s32);
extern void func_002E7B60(), func_002E27B0(), func_002DB600(), func_002E7FA0(), func_002E1CB0(),
    func_002E7FB0();

static inline void start(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    scene->update = func_002E27B0;
    scene->counters[0] = 0;
    scene->counters[1] = 0;
    scene->counters[2] = 0;
    func_001F3620(5, 0);
}

static inline void stop_voice(void)
{
    Voice *voice = D_00428504;
    if (voice != 0 && voice->task != 0) {
        set_task_callback(voice->task, func_002DB600);
        cleanup_audio_routes(voice->route);
        voice->state = 2;
    }
}

static inline void place_actor(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Vector position;

    position.x = 415.0f;
    position.y = 380.0f;
    position.z = 0.0f;
    position.w = 1.0f;
    func_002C8490(scene->actor, &position);
    func_002C84A0(scene->actor, -1);
}

void func_002E74C0(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Settings *settings = (Settings *)D_00496098;

    settings->volumes[0] = scene->music / 255.0f;
    settings->volumes[2] = settings->volumes[1] = scene->sound / 255.0f;
    if (func_002E7310() == 0) {
        set_task_callback(scene->task, func_002E7B60);
        start();
        func_001F3600(10, 0);
    } else {
        func_002ED840(6, -1, 0);
        set_task_callback(scene->task, func_002E7FB0);
    }
    cleanup_audio_routes(2);
    stop_voice();
    scene->leave = func_002E7FA0;
    place_actor();
    scene->draw = func_002E1CB0;
}
