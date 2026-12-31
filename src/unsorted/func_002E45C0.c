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

typedef struct Task Task;

typedef struct Scene {
    u8 unknown_000[0x354];
    Task *vibration;
    f32 vibration_time;
    s32 vibration_port;
    s32 is_vibrating[2];
    u8 unknown_368[8];
    void (*update)();
    u8 unknown_374[0x34];
    s32 selection;
    s32 port;
} Scene;

typedef struct Controls {
    s8 mode;
    s8 vibration;
    s8 buttons[8];
} Controls;

typedef struct Layout {
    s8 buttons[8];
} Layout;

typedef struct Save {
    u8 unknown_00000[0x2BAD2];
    Controls controls[2];
    u8 unknown_2BAE6[8];
    Controls custom[2];
} Save;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

extern Scene *g_mode_reset_word_00428500;
extern Speech *D_00428504;
extern Save D_0046A5B0;
extern f32 D_004960D0[];
extern Pad D_0058664C[], D_0058664E[], D_00586652[], D_005866AC[], D_005866B2[];
extern const Layout D_0040FD60[];
extern const char D_00426C10[];
extern void *memcpy(void *, const void *, u32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void cleanup_audio_routes(s32);
extern void func_002DB600();
extern void func_002DB7C0(s32);
extern void func_002DBBD0(s32, s8 *, s32, s32);
extern void func_002DBF90(s32, s32 *, s32, s32, s32);
extern void func_002E4BD0();
extern void func_002E4C70(void);
extern void func_002E5830();
extern void func_00320990(s32);
extern void func_00320C30(s32, u32, s32);
extern Task *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void retire_tcb_record(Task *);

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

static inline const Layout *get_layout(s8 mode)
{
    return &D_0040FD60[mode];
}

static inline void vibrate(s32 port)
{
    Scene *scene = g_mode_reset_word_00428500;

    scene->vibration = register_tcb(func_002E4BD0, 0, 0x2100, 0x4000, 2, D_00426C10);
    scene->vibration_port = port;
    scene->vibration_time = 0.0f;
}

static inline void reset_buttons(Save *save, s32 port)
{
    Controls *controls = &save->controls[port];

    memcpy(controls->buttons, &D_0040FD60[controls->mode], 8);
    memcpy(save->custom[port].buttons, &D_0040FD60[2], 8);
}

static inline void go_back(Scene *scene)
{
    scene->update = func_002E5830;
    scene->selection = 0;
}

static inline s8 *get_buttons(Controls *custom)
{
    return custom->buttons;
}

void func_002E45C0(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Save *save = &D_0046A5B0;
    s32 port = scene->port;
    Controls *controls = &save->controls[port];
    Controls *custom = &save->custom[port];
    u32 pressed = D_0058664E[port].buttons;
    u32 repeated = D_00586652[port].buttons | D_005866B2[port].buttons;
    u32 held = D_0058664C[port].buttons | D_005866AC[port].buttons;
    s32 selection = scene->selection;
    s32 mode = controls->mode;

    if (selection == 1 && ((pressed & 0x10) || (repeated & 0x10))) {
        play_sound(2);
        go_back(scene);
        return;
    }
    if (scene->selection == 1 && controls->mode == 2) {
        func_002E4C70();
    } else if (pressed & 0x1000) {
        play_sound(5);
        go_back(scene);
    }
    if (pressed & 8) {
        if (scene->selection == 1 && controls->mode == 2) {
            reset_buttons(save, port);
        } else if (scene->selection == 2) {
            func_00320C30(port, 1, 0);
            controls->vibration = 0;
            vibrate(port);
        }
    }
    func_002DBF90(repeated, &scene->selection, 0, 3, 0);
    switch (scene->selection) {
    case 1:
        if (controls->mode == 2 && (held & 0xFF00))
            break;
        func_002DBBD0(repeated, &controls->mode, 3, 1);
        switch (controls->mode) {
        case 0:
        case 1:
            controls->buttons[0] = get_layout(controls->mode)->buttons[0];
            controls->buttons[1] = get_layout(controls->mode)->buttons[1];
            controls->buttons[2] = get_layout(controls->mode)->buttons[2];
            controls->buttons[3] = get_layout(controls->mode)->buttons[3];
            controls->buttons[4] = get_layout(controls->mode)->buttons[4];
            controls->buttons[5] = get_layout(controls->mode)->buttons[5];
            controls->buttons[6] = get_layout(controls->mode)->buttons[6];
            controls->buttons[7] = get_layout(controls->mode)->buttons[7];
            break;
        case 2:
            controls->buttons[0] = get_buttons(custom)[0];
            controls->buttons[1] = get_buttons(custom)[1];
            controls->buttons[2] = get_buttons(custom)[2];
            controls->buttons[3] = get_buttons(custom)[3];
            controls->buttons[4] = get_buttons(custom)[4];
            controls->buttons[5] = get_buttons(custom)[5];
            controls->buttons[6] = get_buttons(custom)[6];
            controls->buttons[7] = get_buttons(custom)[7];
            break;
        }
        break;
    case 2:
        func_002DBBD0(repeated, &controls->vibration, 2, 1);
        if (controls->vibration == 0 && scene->is_vibrating[port] == -1) {
            scene->is_vibrating[port] = 0;
            func_00320C30(port, 1, 0);
            vibrate(port);
        }
        if (controls->vibration == 1) {
            scene->is_vibrating[port] = -1;
            if (scene->vibration) {
                retire_tcb_record(scene->vibration);
                scene->vibration = 0;
            }
            func_00320990(port);
            func_00320C30(port, 1, 1);
        }
        break;
    }
    {
        s8 tracks[3] = {0x1E, 0x14, 0x17};

        switch (selection) {
        case 1:
            func_002DB7C0(tracks[selection] + controls->mode);
            break;
        case 2:
            func_002DB7C0(tracks[selection]);
            break;
        }
    }
    if (selection != scene->selection || mode != controls->mode)
        stop_speech();
    custom->mode = controls->mode;
    custom->vibration = controls->vibration;
}
