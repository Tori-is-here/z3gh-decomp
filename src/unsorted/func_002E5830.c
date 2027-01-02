#include "m2c_prelude.h"
#include "task_callback.h"

#pragma opt_dead_assignments off

typedef struct Controls {
    s8 mode, vibration;
    s8 buttons[8];
} Controls;

typedef struct Game {
    u8 unknown_00000[0x2BAD2];
    Controls edited[2];
    u8 unknown_2BAE6[8];
    Controls controls[2];
} Game;

typedef struct Speech {
    u8 unknown_00[0x10];
    void *task;
    u8 unknown_14[0x24];
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;

typedef struct SceneState {
    u8 unknown_000[0x18];
    void *title;
    u8 unknown_01C[0x24];
    void *menu;
    u8 unknown_044[0x304];
    void *task;
    u8 unknown_34C[8];
    void *test_task;
    f32 test_time;
    s32 test_player;
    s32 testing[2];
    void *left, *right;
    void (*callbacks[7])(void);
    s32 unknown_38C;
    u8 unknown_390[4];
    s32 unknown_394;
    u8 unknown_398[0x10];
    s32 unknown_3A8;
    s32 selection;
    u8 unknown_3B0[4];
    s32 unknown_3B4;
    f32 unknown_3B8, unknown_3BC;
    u8 unknown_3C0[0xC];
    s32 unknown_3CC, unknown_3D0;
} SceneState;

extern SceneState *g_mode_reset_word_00428500;
extern Speech *D_00428504;
extern f32 D_004960D0[];
extern s8 D_0040FD60[][8], D_0040FD70[][8];
extern u8 D_00426C10[];
extern Game D_0046A5B0;

typedef struct Pad {
    u16 pressed;
    u8 unknown_02[2];
    u16 repeated;
    u8 unknown_06[0x5E];
    u16 stick;
    u8 unknown_66[0x52];
} Pad;

extern Pad D_0058664E[2];
extern void cleanup_audio_routes(s32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_002C8490(void *, f32 *);
extern void func_002C84A0(void *, s64);
extern void func_002DB600(void);
extern void func_002DB7C0(s32);
extern void func_002DBE60(s32, s32 *, s32, s32);
extern void func_002E00B0(void);
extern void func_002E1EF0(void);
extern void func_002E2270(void);
extern void func_002E2310(void);
extern void func_002E2550(void);
extern void func_002E45C0(void);
extern void func_002E4BD0(void);
extern void func_002E5820(void);
extern void func_002E6D60(void);
extern void func_002E8AD0(void);
extern void func_00320990(s32);
extern void func_00320C30(s32, u32, s32);
extern void *memcpy(void *, const void *, u32);
extern void *register_tcb(void (*)(void), s32, s32, s32, s32, void *);
extern void retire_tcb_record(void *);
extern void set_render_record_value(void *, s32, f32);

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

static inline void set_left(s32 value)
{
    SceneState *scene = g_mode_reset_word_00428500;
    f32 position[4];
    position[0] = 415.0f;
    position[1] = 380.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    func_002C8490(scene->left, position);
    func_002C84A0(scene->left, value);
}

static inline void set_right(s32 value)
{
    SceneState *scene = g_mode_reset_word_00428500;
    f32 position[4];
    position[0] = 445.0f;
    position[1] = 390.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    func_002C8490(scene->right, position);
    func_002C84A0(scene->right, value);
}

static inline void start_test(s32 player)
{
    SceneState *scene = g_mode_reset_word_00428500;
    scene->test_task = register_tcb(func_002E4BD0, 0, 0x2100, 0x4000, 2, D_00426C10);
    scene->test_player = player;
    scene->test_time = 0.0f;
}

static inline void stop_test(SceneState *scene)
{
    s32 i;
    if (scene->test_task != NULL) {
        retire_tcb_record(scene->test_task);
        for (i = 0; i < 2; i++)
            func_00320990(i);
    }
}

static inline void reset_menu(void)
{
    SceneState *scene = g_mode_reset_word_00428500;
    scene->unknown_38C = 0;
    scene->unknown_394 = 0;
    scene->unknown_3B4 = 0;
    scene->unknown_3A8 = 0;
    scene->callbacks[0] = func_002E6D60;
}

static inline void copy_layout(Controls *const controls)
{
    const s32 mode = controls->mode;
    memcpy(controls->buttons, D_0040FD60[mode], 8);
}

static inline void clear_custom(Controls *custom)
{
    memcpy(custom->buttons, D_0040FD70, 8);
}

/* unused_mode is never used, but without it the compiler works out the address of the row twice. */
static inline void reset_buttons(Game *game, s32 player)
{
    copy_layout(&game->edited[player]);
    {
        s8 unused_mode = game->controls[player].mode;
        clear_custom(&game->controls[player]);
    }
}

void func_002E5830(void)
{
    s32 second;
    Controls *controls;
    s32 first;
    s32 pressed;
    Game *game;
    s32 player;
    Controls *edited;
    SceneState *scene;

    scene = g_mode_reset_word_00428500;
    player = scene->selection;
    game = &D_0046A5B0;
    edited = &game->edited[player];
    controls = &game->controls[player];
    pressed = D_0058664E[0].pressed | D_0058664E[1].pressed;
    first = D_0058664E[0].repeated | D_0058664E[0].stick;
    second = D_0058664E[1].repeated | D_0058664E[1].stick;
    if ((D_0058664E[player].repeated | D_0058664E[player].stick) == 0x40) {
        play_sound(2);
        scene->callbacks[0] = func_002E45C0;
        scene->unknown_3A8 = 1;
        return;
    } else {
        if (D_0058664E[player].pressed == 8) {
            if (scene->testing[player] != 0 || !(scene->test_time < 60.0f)) {
                scene->testing[player] = 0;
                stop_test(scene);
                start_test(player);
            }
            edited->mode = 0;
            edited->vibration = 0;
            func_00320C30(player, 1, 0);
            reset_buttons(game, player);
        }
        func_002DBE60(first | second, &scene->selection, 2, 1);
        func_002DB7C0(scene->selection + 30);
        if (player != scene->selection)
            stop_speech();
        if (pressed & 0x1000) {
            play_sound(5);
            set_left(-1);
            set_right(-1);
            cleanup_audio_routes(2);
            stop_speech();
            scene->unknown_3B4 = 0;
            scene->unknown_3CC = 0;
            reset_menu();
            scene->callbacks[0] = func_002E5820;
            scene->callbacks[1] = func_002E00B0;
            set_render_record_value(scene->title, 1, 60.0f);
            scene->unknown_3D0 = 0;
            scene->unknown_3BC = 0.0f;
            set_render_record_value(scene->menu, 1, 0.0f);
            scene->callbacks[2] = func_002E2550;
            scene->unknown_3B8 = 0.0f;
            scene->unknown_3B4 = 0;
            scene->callbacks[3] = func_002E2310;
            scene->callbacks[4] = func_002E2270;
            scene->callbacks[6] = func_002E1EF0;
            set_task_callback(scene->task, func_002E8AD0);
        }
        controls->mode = edited->mode;
        controls->vibration = edited->vibration;
    }
}
