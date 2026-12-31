#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Screen {
    void *source;
    u8 *textures;
    void *text;
    u8 unknown_0C[0x3E];
    u8 choice;
    u8 unknown_4B;
    s8 state;
    u8 unknown_4D[3];
    f32 time;
} Screen;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Screen *screen;
} Task;

typedef struct Match {
    u8 mode;
    s8 unknown_01;
    s16 values[12];
} Match;

typedef struct Pad {
    s32 kind;
    u8 unknown_04[0x58];
} Pad;

extern Pad g_pads[];
extern Match D_00578810;
extern s16 D_0057E69A[], D_0057E6EA[];
extern s8 D_0046A5CD[], D_0046A5D6[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_002BD7D0(u64, u8);
extern void func_002C84A0(void *, s16);
extern void func_002D8B60(Screen *, s32);
extern void func_002D8FA0(Screen *);
extern void set_resource_translation_context(u8 *, s32);
extern void flush_render_queue_records(void);
extern void initialize_scene_effect_render_nodes(Screen *);
extern void func_001F3600(s32, s32);
extern void func_001F3620(s32, s32);
extern void func_002D95A0();
extern void func_002D9620();

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline s32 is_pressed(s32 buttons)
{
    return (D_0058664E[0] | D_00586706[0]) & buttons;
}

static inline s32 is_repeated(s32 buttons)
{
    return (D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0])) & buttons;
}

static inline s32 choose_pads(s32 choice)
{
    s32 is_ready = 1;
    switch (choice) {
    case 0:
        D_0057E69A[0] = 0;
        D_0057E6EA[0] = -1;
        D_0046A5D6[0] = !((D_0058664E[0] & 0x4000) != 0);
        D_0046A5CD[0] = 0;
        break;
    case 1:
        if (g_pads[0].kind != 3 || g_pads[2].kind != 3) {
            play_sound(6);
            is_ready = 0;
            break;
        }
        D_0057E69A[0] = 0;
        D_0057E6EA[0] = 1;
        break;
    case 2:
        D_0057E69A[0] = -1;
        D_0057E6EA[0] = -1;
        break;
    }
    return is_ready;
}

static inline void start_match(s32 mode)
{
    D_00578810.mode = mode;
    D_00578810.unknown_01 = 0;
    D_00578810.values[0] = 0;
    D_00578810.values[1] = 0;
    D_00578810.values[2] = 0;
    D_00578810.values[3] = 0;
    D_00578810.values[4] = 0;
    D_00578810.values[5] = 1;
    D_00578810.values[6] = 0;
    D_00578810.values[7] = 0;
    D_00578810.values[8] = 0;
    D_00578810.values[9] = 0;
    D_00578810.values[10] = 0;
    D_00578810.values[11] = 0;
}

void func_002D9670(Task *task)
{
    Screen *screen = task->screen;
    func_002D8B60(screen, 0);
    if (is_pressed(1))
        func_002BD7D0(0x0080004000040000, 3);
    if (is_pressed(0x4000)) {
        if (choose_pads(screen->choice)) {
            play_sound(3);
            func_002C84A0(screen->text, -1);
            start_match(screen->choice);
            screen->state = 5;
            screen->time = 60.0f;
            initialize_scene_effect_render_nodes(screen);
            func_001F3620(0x18, 0);
            set_task_callback(task, func_002D95A0);
        }
    } else if (is_pressed(0x1000)) {
        play_sound(5);
        screen->state = 6;
        func_002C84A0(screen->text, -1);
        func_001F3620(5, 0);
        func_001F3600(0xA, 0);
        set_task_callback(task, func_002D9620);
    } else if (is_repeated(0x50)) {
        play_sound(2);
        func_002D8B60(screen, 1);
        if (is_repeated(0x10)) {
            if (screen->choice == 0)
                screen->choice = 2;
            else
                screen->choice--;
        } else {
            if (screen->choice == 2)
                screen->choice = 0;
            else
                screen->choice++;
        }
    }
    use_textures(screen->textures, 0x1000);
    func_002D8FA0(screen);
    flush_render_queue_records();
}
