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

typedef struct Scene {
    u8 unknown_000[0x20];
    void *nodes[200];
    u8 unknown_340[0x28];
    void *cursor;
    u8 unknown_36C[4];
    void (*update)();
    u8 unknown_374[4];
    void (*show)();
    void (*callback_37C)();
    void (*callback_380)();
    u8 unknown_384[4];
    void (*callback_388)();
    u8 unknown_38C[4];
    void (*callback_390)();
    u8 unknown_394[4];
    void (*callback_398)();
    u8 unknown_39C[8];
    s32 selection;
    u8 unknown_3A8[4];
    s32 is_second_player;
    u8 unknown_3B0[4];
    s32 state;
    u8 unknown_3B8[4];
    s32 unknown_3BC;
    u8 unknown_3C0[8];
    f32 unknown_3C8;
    u8 unknown_3CC[4];
    f32 frame;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern f32 D_004960D0[];

extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void cleanup_audio_routes(s32);
extern void set_render_record_value(void *, s32, f32);
extern void func_002BD7D0(u64, u8);
extern void func_002C8490(void *, void *);
extern void func_002C84A0(void *, s32);
extern void func_002DB600();
extern void func_002DB7C0(s32);
extern void func_002DBF90(s32, s32 *, s32, s32, s32);
extern void func_002E14F0();
extern void func_002E1890();
extern void func_002E1F90();
extern void func_002E2390();
extern void func_002E27B0();
extern void func_002E6B20();
extern void func_002E74C0(void);

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

extern Pad D_0058664E[], D_00586652[], D_005866B2[];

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

static inline void set_cursor(s32 value)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 position[4];
    position[0] = 415.0f;
    position[1] = 380.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    func_002C8490(scene->cursor, position);
    func_002C84A0(scene->cursor, value);
}

static inline void change_description(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    scene->frame = 25.0f;
    set_render_record_value(scene->nodes[23], 1, 25.0f);
    set_render_record_value(scene->nodes[24], 1, 0.0f);
    set_render_record_value(scene->nodes[32], 1, 0.0f);
    set_render_record_value(scene->nodes[35], 1, 0.0f);
    set_render_record_value(scene->nodes[39], 1, 0.0f);
    set_render_record_value(scene->nodes[40], 1, 0.0f);
    set_render_record_value(scene->nodes[153], 1, 0.0f);
    set_render_record_value(scene->nodes[158], 1, 0.0f);
    set_render_record_value(scene->nodes[180], 1, 0.0f);
    set_render_record_value(scene->nodes[193], 1, 0.0f);
    scene->callback_398 = func_002E14F0;
    cleanup_audio_routes(2);
}

static inline s32 get_pressed(void)
{
    return D_0058664E[0].buttons | D_0058664E[1].buttons;
}

static inline s32 get_repeated(void)
{
    return (D_00586652[0].buttons | D_005866B2[0].buttons) | (D_00586652[1].buttons | D_005866B2[1].buttons);
}

static inline void show_cursor(Scene *scene)
{
    set_render_record_value(scene->nodes[10], 1, 0.0f);
    scene->unknown_3C8 = 60.0f;
}

static inline void explain(s32 selection)
{
    s8 tracks[7] = {2, 3, 4, 5, 7, 34, 9};
    func_002DB7C0(tracks[selection]);
}

/* Option menu: leaves it, opens the chosen page, or moves the cursor and changes the description. */
void func_002E6D60(void)
{
    Scene *scene;
    u32 pressed;
    s32 repeated;
    s32 selection;
    scene = g_mode_reset_word_00428500;
    selection = scene->selection;
    pressed = get_pressed();
    repeated = get_repeated();
    if (pressed & 1) {
        func_002BD7D0(0x0100004000040000, 3);
        return;
    } else {
        if (pressed & 0x4000) {
            play_sound(3);
            switch ((s32)selection) {
            case 2:
                scene->callback_388 = 0;
                set_render_record_value(scene->nodes[22], 1, 0.0f);
                set_render_record_value(scene->nodes[15], 1, 0.0f);
                set_render_record_value(scene->nodes[16], 1, 0.0f);
                set_render_record_value(scene->nodes[10], 1, 0.0f);
                scene->callback_37C = func_002E2390;
                scene->callback_380 = func_002E1F90;
                if (D_0058664E[0].buttons & 0x4000)
                    scene->is_second_player = 0;
                else
                    scene->is_second_player = 1;
                scene->show = func_002E27B0;
            case 3:
                if ((s32)selection == 3)
                    show_cursor(scene);
            case 0:
            case 1:
            case 4:
            case 5:
                scene->state = 0;
                scene->unknown_3BC = 0;
                scene->update = func_002E6B20;
                scene->callback_390 = func_002E1890;
                set_cursor(-1);
                cleanup_audio_routes(2);
                stop_speech();
                return;
            case 6:
                set_render_record_value(scene->nodes[10], 1, 0.0f);
                func_002E74C0();
                cleanup_audio_routes(2);
                return;
            }
        }
        if (pressed & 0x1000) {
            play_sound(5);
            func_002E74C0();
            return;
        }
        func_002DBF90(repeated, &scene->selection, 0, 7, 1);
        if (selection != scene->selection) {
            change_description();
            stop_speech();
        }
        explain(scene->selection);
    }
}
