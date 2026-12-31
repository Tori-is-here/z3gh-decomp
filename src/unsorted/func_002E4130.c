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

typedef struct Scene {
    u8 unknown_000[0x48];
    void *node;
    u8 unknown_04C[0x304];
    void *task;
    u8 unknown_354[0x14];
    void *cursor;
    u8 unknown_36C[4];
    void (*update)();
    void (*unknown_374)();
    void (*unknown_378)();
    void (*unknown_37C)();
    void (*unknown_380)();
    u8 unknown_384[4];
    s32 unknown_388;
    s32 unknown_38C;
    s32 unknown_390;
    s32 unknown_394;
    s32 unknown_398;
    u8 unknown_39C[0xC];
    s32 selection;
    u8 unknown_3AC[8];
    f32 state;
    u8 unknown_3B8[0x10];
    f32 time;
    u8 unknown_3CC[0x70];
    s32 is_secret;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void cleanup_audio_routes(s32);
extern void func_002BD7D0(u64, u8);
extern void func_002DB600();
extern void func_002DB7C0(s32);
extern void func_002DBF90(s32, s32 *, s32, s32, s32);
extern void func_002E6D60();
extern u16 D_0058664C[], D_005866AC[], D_00586704[], D_00586764[];
extern f32 D_0042803C;
extern void func_002C8490(void *, void *);
extern void func_002C84A0(void *, s32);
extern void set_render_record_value(void *, s32, f32);
extern void func_002E2390();
extern void func_002E2B20();
extern void func_002E1F90();
extern void func_002E27B0();
extern void func_002E6AD0();

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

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

static inline s32 is_combination(void)
{
    s32 held = D_0058664C[0] | D_005866AC[0] | (D_00586704[0] | D_00586764[0]);

    if ((held & 0x100) && (held & 0x200) && (held & 0x400) && (held & 0x800))
        return 1;
    return 0;
}

static inline void move_cursor(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Vector4 position;

    position.x = 415.0f;
    position.y = 380.0f;
    position.z = 0.0f;
    position.w = 1.0f;
    func_002C8490(scene->cursor, &position);
    func_002C84A0(scene->cursor, -1);
}

static inline void go_back(void)
{
    Scene *scene = g_mode_reset_word_00428500;

    scene->unknown_38C = 0;
    scene->unknown_394 = 0;
    scene->state = 0.0f;
    scene->selection = 0;
    scene->update = func_002E6D60;
}

void func_002E4130(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    s32 selection = scene->selection;
    u32 pressed = D_0058664E[0] | D_00586706[0];
    u32 repeated = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);

    if (pressed & 1) {
        func_002BD7D0(0x80004000040000, 3);
        return;
    }
    if (is_combination() == 1)
        scene->is_secret = 1;
    else
        scene->is_secret = 0;
    if (pressed & 0x4000) {
        play_sound(3);
        move_cursor();
        stop_speech();
        scene->state = 0.0f;
        scene->unknown_37C = func_002E2390;
        scene->unknown_374 = func_002E2B20;
        scene->unknown_398 = 0;
        scene->unknown_388 = 0;
        scene->unknown_390 = 0;
        scene->unknown_38C = 0;
        set_render_record_value(scene->node, 1, 0.0f);
        scene->unknown_388 = 0;
        scene->unknown_380 = func_002E1F90;
        scene->unknown_378 = func_002E27B0;
        scene->update = func_002E6AD0;
        return;
    }
    func_002DBF90(repeated, &scene->selection, 0, 2, 1);
    {
        s8 tracks[3] = {24, 26, 25};

        scene->time += D_0042803C;
        if (scene->time > 60.0f)
            func_002DB7C0(tracks[scene->selection]);
    }
    if (selection != scene->selection)
        stop_speech();
    if (pressed & 0x1000) {
        play_sound(5);
        say(5);
        go_back();
        scene->state = 31.0f;
    }
}
