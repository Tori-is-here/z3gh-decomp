#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Speech {
    u8 unknown_00[8];
    void *track;
    u32 resource;
    void *task;
    f32 step;
    void (*finished)(void);
    s32 mouth;
    f32 time;
    s32 track_index;
    s32 track_count;
    void *node;
    f32 delay;
    f32 waited;
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;

typedef struct Scene {
    u8 unknown_000[8];
    void *request;
    u8 *data;
    void *characters;
    s32 textures;
    u8 unknown_018[0x358];
    void (*update)();
    u8 unknown_374[0x18];
    s32 unknown_38C;
    s32 unknown_390;
    s32 unknown_394;
    u8 unknown_398[0x10];
    s32 unknown_3A8;
    u8 unknown_3AC[8];
    s32 unknown_3B4;
} Scene;

typedef struct Setup {
    u8 unknown_00[0x41];
    s8 language;
} Setup;

extern Speech *D_00428504;
extern Scene *g_mode_reset_word_00428500;
extern s8 D_0042850C;
extern u8 D_00496098[];
extern s8 D_004960D9[];
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586652[], D_00586706[], D_0058670A[];
extern const char D_00426A90[], D_00426AB0[], D_00426AD0[], D_00426AF0[];
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_00145200(s32, s32, f32);
extern void cleanup_audio_routes(s32);
extern s32 queue_file_category_path(s32, const char *, s32);
extern void func_002DB530();
extern void func_002DB600();
extern void func_002DB7C0(s32);
extern void func_002DBBD0(s32, s8 *, s32, s32);
extern void func_002DC530(void);
extern void func_002E6D60();

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, 0);
}

static inline void start_speech(u32 resource, s32 track, f32 delay)
{
    Speech *speech = D_00428504;

    set_task_callback(speech->task, func_002DB530);
    speech->waited = 0;
    D_00428504->time = 0;
    speech->resource = resource;
    speech->delay = delay;
    speech->track_index = track;
    speech->finished = 0;
    speech->state = 0;
}

static inline void say(s32 number)
{
    s32 lines[37] = {
        0x10F9, 0x10FA, 0x10FB, 0x10FC, 0x10FD, 0x10FE, 0x10FF, 0x1100, 0x1101, 0x1102,
        0x1103, 0x1104, 0x1105, 0x1106, 0x1107, 0x1108, 0x1109, 0x110A, 0x110B, 0x110C,
        0x110D, 0x110E, 0x110F, 0x1110, 0x1111, 0x1112, 0x1113, 0x1114, 0x1115, 0x1116,
        0x1117, 0x1118, 0x1119, 0x111A, -1,     -1,     -1,
    };

    if (number != -1 && lines[number] != -1) {
        Speech *speech = D_00428504;

        s32 track = number;

        if (track < 0 || track >= speech->track_count)
            track = 0;
        speech->track_index = track;
        speech->time = 0;
        start_speech(lines[number] | 0x20000, number, 30.0f);
    }
}

static inline void stop_speech(void)
{
    Speech *speech = D_00428504;

    if (speech != NULL && speech->task != NULL) {
        set_task_callback(speech->task, func_002DB600);
        cleanup_audio_routes(speech->route);
        speech->state = 2;
    }
}

static inline void set_language(s32 language)
{
    const char *first[2] = {D_00426A90, D_00426AB0};
    const char *second[2] = {D_00426AD0, D_00426AF0};

    if (language < 0 || language >= 2)
        language = 1;
    D_004960D9[0] = language;
    queue_file_category_path(2, first[language], 0);
    queue_file_category_path(3, second[language], 1);
}

static inline void restart_scene(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    scene->unknown_38C = 0;
    scene->unknown_394 = 0;
    scene->unknown_3B4 = 0;
    scene->unknown_3A8 = 0;
    scene->update = func_002E6D60;
}

/* Runs the voice language menu. */
void func_002DC620(void)
{
    s32 choices[2] = {36, 35};
    Setup *setup = (Setup *)D_00496098;
    Scene *scene = g_mode_reset_word_00428500;
    s32 pressed = D_0058664E[0] | D_00586706[0];
    s32 old = D_0042850C;
    s32 is_done = 0;

    func_002DBBD0(D_00586652[0] | D_0058670A[0], &D_0042850C, 2, 1);
    if (pressed & 0x4000) {
        play_sound(3);
        is_done = 1;
    }
    if (pressed & 0x1000) {
        play_sound(5);
        is_done = 1;
    }
    func_002DB7C0(choices[D_0042850C]);
    if (old != D_0042850C)
        say(choices[D_0042850C]);
    if (is_done) {
        if (D_0042850C != setup->language) {
            stop_speech();
            set_language(D_0042850C);
            scene->update = func_002DC530;
            return;
        } else {
            restart_scene();
            say(34);
            return;
        }
    }
}
