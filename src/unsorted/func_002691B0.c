#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Menu {
    u8 unknown_00[0x38];
    f32 step;
    s32 time;
    s32 state;
    s8 started;
    u8 choice;
    u8 count;
    u8 unknown_47[0x1D];
    void *text;
    s32 route;
    u8 phase;
} Menu;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x14];
    Menu *menu;
} Task;

extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_002BD7D0(u64, u8);
extern void func_00268E50(Menu *);
extern void func_002C84A0(void *, s16);
extern void func_002681D0(Menu *);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_state(s32, s32);
extern void cleanup_audio_routes(s32);
extern void func_002ED860(s32, s32);
extern void func_002ED840(s32, s32, s32);
extern void begin_fade_increment_with_callbacks(s32, void *, s32);
extern void func_00268F80();
extern void func_00268F90();
extern void func_00268FF0();
extern void func_00269110();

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

static inline void speak(Menu *menu)
{
    s32 lines[3] = {0x10F2, 0x10F3, 0x10F4};
    s32 choice = menu->choice;
    menu->state = choice + 1;
    menu->time = 0;
    menu->route = request_audio_resource_on_route(1, lines[choice] | 0x20000, 0);
}

void func_002691B0(Task *task)
{
    Menu *menu = task->menu;
    if (is_pressed(1))
        func_002BD7D0(0x0080004000040000, 3);
    func_00268E50(menu);
    if (is_pressed(0x4000)) {
        play_sound(3);
        switch (menu->choice) {
        case 0:
            func_002ED860(0, 1);
            func_002ED840(0, -1, 0);
            set_task_callback(task, func_00268FF0);
            break;
        case 1:
            func_002ED860(0, 1);
            func_002ED840(1, -1, 0);
            set_task_callback(task, func_00268FF0);
            break;
        default:
            begin_fade_increment_with_callbacks(-1, func_00268F80, 0);
            set_task_callback(task, func_00268F90);
            break;
        }
        return;
    }
    if (is_repeated(0x50)) {
        play_sound(2);
        if (is_repeated(0x10)) {
            if (menu->choice != 0)
                menu->choice--;
            else
                menu->choice = menu->count - 1;
        } else {
            if (menu->choice >= menu->count - 1)
                menu->choice = 0;
            else
                menu->choice++;
        }
        func_002C84A0(menu->text, menu->choice + 1);
        speak(menu);
        menu->phase = (menu->choice + 1) * 2;
        set_audio_route_state(menu->route, 1);
        menu->started = 0;
        menu->step = 5.0f;
        return;
    }
    {
        func_002681D0(menu);
        if (!is_pressed(0x1000))
            return;
        {
            play_sound(5);
            cleanup_audio_routes(menu->route);
            menu->started = 0;
            func_002C84A0(menu->text, -1);
            set_task_callback(task, func_00269110);
        }
    }
}
