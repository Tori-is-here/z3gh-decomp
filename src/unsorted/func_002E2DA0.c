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

typedef struct Source {
    u8 unknown_00[0x1C];
    void **timelines;
} Source;

typedef struct Scene {
    u8 unknown_000[0x10];
    Source *source;
    u8 unknown_014[0x304];
    void *nodes[3];
    u8 unknown_324[0x4C];
    void (*update)();
    u8 unknown_374[0x18];
    s32 unknown_38C;
    u8 unknown_390[4];
    s32 unknown_394;
    u8 unknown_398[0x10];
    s32 selection;
    u8 unknown_3AC[8];
    s32 state;
    u8 unknown_3B8[0x64];
    s32 *values[3];
    s32 counts[3];
    s32 volumes[2];
} Scene;

typedef struct Settings {
    u8 unknown_00[0x30];
    s32 is_mono;
    f32 music_volume;
    f32 sound_volume;
    f32 voice_volume;
} Settings;

extern Settings D_00496098;
extern u16 D_0058664C[], D_005866AC[], D_00586704[], D_00586764[];
extern u16 D_00586650[], D_005866B0[], D_00586708[], D_00586768[];
extern f32 D_004960D4[];
extern s32 call_sif_rpc_operation_0x1c(s32);
extern void func_00161300(s32);
extern void func_002DBE60(s32, s32 *, s32, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern Scene *g_mode_reset_word_00428500;
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern void collect_render_node_graph(void *, s32);
extern void *acquire_render_record_node(void *, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void cleanup_audio_routes(s32);
extern void func_002BD7D0(u64, u8);
extern void func_002DB600();
extern void func_002DB7C0(s32);
extern void func_002DBF90(s32, s32 *, s32, s32, s32);
extern void func_002E6D60();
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
    s32 line = lines[number];

    if (number != -1 && line != -1) {
        Speech *speech = D_00428504;
        s32 track = number;

        if (speech->track_count <= track || track < 0)
            track = 0;
        speech->track_index = track;
        speech->time = 0;
        start_speech(line | 0x20000, number, 30.0f);
    }
}

static inline void show_value(void **node, s32 number)
{
    Scene *scene = g_mode_reset_word_00428500;

    if (*node)
        collect_render_node_graph(*node, 1);
    *node = acquire_render_record_node(scene->source->timelines[number], 0.0f);
}

static inline u32 get_held(void)
{
    return D_0058664C[0] | D_005866AC[0] | (D_00586704[0] | D_00586764[0]);
}

static inline void slide_value(s32 *value, s32 count, s32 policy)
{
    u32 held = get_held();
    s32 lower[2] = {0, count - 1};
    s32 upper[2] = {count - 1, 0};

    if (held & 0x80) {
        *value -= 5;
        if (*value < 0)
            *value = lower[policy];
    } else if (held & 0x20) {
        *value += 5;
        if (*value >= count)
            *value = upper[policy];
    }
}

static inline void show_speaker(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    show_value(&scene->nodes[0], 106 - *scene->values[0]);
}

static inline void set_sound_volumes(Settings *settings)
{
    s32 i;

    for (i = 1; i < 3; i++)
        set_audio_route_gain(i, settings->sound_volume);
}

static inline void set_volumes(Settings *settings)
{
    set_audio_route_gain(0, settings->music_volume);
    set_sound_volumes(settings);
}

static inline void play_sample(void)
{
    set_audio_route_gain(2, D_004960D4[0]);
    set_audio_route_state(2, 0);
    request_audio_resource_on_route(2, 0x2111B, 0);
}

static inline void change_sound_volume(Settings *settings)
{
    set_sound_volumes(settings);
    play_sample();
}

/* Runs the sound options: speaker mode, music and sound volume. */
void func_002E2DA0(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Settings *current;
    Settings *settings = &D_00496098;
    s32 selection = scene->selection;
    u32 pressed = D_0058664E[0] | D_00586706[0];
    u32 held = get_held();
    u32 repeated = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
    u32 released = D_00586650[0] | D_005866B0[0] | (D_00586708[0] | D_00586768[0]);
    s32 first[3] = {106, 102, 104};

    current = settings;
    if (pressed & 1) {
        func_002BD7D0(0x0004004100000000, 3);
        return;
    }
    if (repeated & 0xA0) {
        if (selection == 0) {
            func_002DBE60(repeated, scene->values[0], scene->counts[0], 0);
            show_speaker();
            if (current->is_mono == 0) {
                func_00161300(1);
                call_sif_rpc_operation_0x1c(0);
            } else {
                func_00161300(0);
                call_sif_rpc_operation_0x1c(1);
            }
        }
    }
    if (held & 0xA0) {
        if (selection == 1) {
            slide_value(scene->values[1], scene->counts[1], 0);
            current->music_volume = scene->volumes[0] / 255.0f;
            set_audio_route_gain(0, current->music_volume);
        } else if (selection == 2) {
            slide_value(scene->values[2], scene->counts[2], 0);
            current->voice_volume = current->sound_volume = scene->volumes[1] / 255.0f;
        }
    } else if ((pressed & 0x4000) && selection == 3) {
        play_sound(3);
        current->is_mono = 1;
        current->music_volume = 1.0f;
        current->sound_volume = 1.0f;
        current->voice_volume = 1.0f;
        scene->volumes[0] = 255;
        scene->volumes[1] = 255;
        stop_speech();
        current->music_volume = scene->volumes[0] / 255.0f;
        current->voice_volume = current->sound_volume = scene->volumes[1] / 255.0f;
        set_audio_route_gain(0, current->music_volume);
        set_audio_route_gain(2, current->voice_volume);
        play_sample();
        scene->values[1] = &scene->volumes[0];
        scene->values[2] = &scene->volumes[1];
        show_value(&scene->nodes[0], first[0] - *scene->values[0]);
    }
    if (released & 0xA0) {
        if (selection == 2) {
            stop_speech();
            change_sound_volume(current);
        }
    }
    func_002DBF90(repeated, &scene->selection, 0, 4, 1);
    {
        s8 tracks[4] = {27, 28, 29, 11};

        func_002DB7C0(tracks[scene->selection]);
    }
    if (selection != scene->selection) {
        stop_speech();
        set_volumes(current);
    }
    if (pressed & 0x1000) {
        Scene *next;

        set_volumes(current);
        play_sound(5);
        say(7);
        next = g_mode_reset_word_00428500;
        next->unknown_38C = 0;
        next->unknown_394 = 0;
        next->state = 0;
        next->selection = 0;
        next->update = func_002E6D60;
    }
}
