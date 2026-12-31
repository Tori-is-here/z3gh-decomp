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
    u8 unknown_2C[4];
    f32 delay;
    f32 waited;
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;

extern Speech *D_00428504;
extern void func_002DB530();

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

typedef struct Source {
    u8 unknown_00[0x1C];
    void **timelines;
} Source;

typedef struct Settings {
    s16 unknown_00, unknown_02, limit;
} Settings;

typedef struct Scene {
    u8 unknown_000[0x10];
    Source *source;
    u8 unknown_014[0x80];
    void *nodes[3];
    u8 unknown_0A0[0x2D0];
    void (*update)();
    u8 unknown_374[0x18];
    s32 unknown_38C;
    u8 unknown_390[4];
    s32 unknown_394;
    u8 unknown_398[0x10];
    s32 selection;
    u8 unknown_3AC[8];
    s32 state;
    u8 unknown_3B8[0x48];
    s16 *values[3];
    s32 counts[3];
    s16 limit;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern u8 D_00496098[];
extern void collect_render_node_graph(void *, s32);
extern void *acquire_render_record_node(void *, f32);
extern void func_002DBD20(s32, s16 *, s32, s32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void cleanup_audio_routes(s32);
extern void func_002BD7D0(u64, u8);
extern void func_002DB600();
extern void func_002DB7C0(s32);
extern void func_002DBF90(s32, s32 *, s32, s32, s32);
extern void func_002E6D60();

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void stop_speech(void)
{
    Speech *speech = D_00428504;

    if (speech != 0 && speech->task != 0) {
        set_task_callback(speech->task, func_002DB600);
        cleanup_audio_routes(speech->route);
        speech->state = 2;
    }
}

static inline void say(s8 number)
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

        if (speech->track_count <= track || track < 0)
            track = 0;
        speech->track_index = track;
        speech->time = 0;
        start_speech(lines[number] | 0x20000, number, 30.0f);
    }
}

static inline void show_value(void **node, s32 number)
{
    Scene *scene = g_mode_reset_word_00428500;

    if (*node)
        collect_render_node_graph(*node, 1);
    *node = acquire_render_record_node(scene->source->timelines[number], 0.0f);
}

void func_002E61D0(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Settings *settings = (Settings *)D_00496098;
    s32 selection = scene->selection;
    u32 pressed = D_0058664E[0] | D_00586706[0];
    u32 repeated = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
    s32 first[3] = {80, 93, 88};

    if (pressed & 1) {
        func_002BD7D0(0x0004004100000000, 3);
        return;
    }
    if (repeated & 0xA0) {
        if (selection != 3) {
            func_002DBD20(repeated, scene->values[selection], scene->counts[selection], 0);
            show_value(&scene->nodes[selection], *scene->values[selection] + first[selection]);
            if (selection == 1) {
                s16 limits[5] = {60, 90, 120, 180, -1};
                settings->limit = limits[scene->limit];
            }
        }
    }
    if ((pressed & 0x4000) && selection == 3) {
        s32 i;

        play_sound(3);
        settings->limit = -1;
        settings->unknown_00 = 1;
        settings->unknown_02 = 1;
        scene->limit = 4;
        for (i = 0; i < 3; i++)
            show_value(&scene->nodes[i], *scene->values[i] + first[i]);
    }
    func_002DBF90(repeated, &scene->selection, 0, 4, 1);
    {
        s8 tracks[4] = {12, 14, 13, 11};

        func_002DB7C0(tracks[scene->selection]);
    }
    if (selection != scene->selection)
        stop_speech();
    if (pressed & 0x1000) {
        Scene *next;

        play_sound(5);
        say(2);
        next = g_mode_reset_word_00428500;
        next->unknown_38C = 0;
        next->unknown_394 = 0;
        next->state = 0;
        next->selection = 0;
        next->update = func_002E6D60;
    }
}
