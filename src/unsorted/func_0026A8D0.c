#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Menu {
    u8 unknown_00[0x90];
    void *text;
    u16 state;
    u8 choice, count;
    u8 unknown_98[4];
    f32 unknown_9C, time;
    s32 route;
    u8 phase;
} Menu;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Menu *menu;
} Task;

extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[], D_004960D4[];
extern s16 D_00422978[];
extern u8 D_0046A5D5[], D_0046A5D6[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_0026A530(Menu *);
extern void func_002BD7D0(u64, u8);
extern void func_001F3620(s32, s32);
extern void func_001F3600(s32, s32);
extern void func_002F3610(void);
extern void func_00269E20(Menu *);
extern void func_00269FD0(Menu *);
extern void func_002C84A0(void *, s16);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 get_audio_route_state(s32);
extern void cleanup_audio_routes(s32);
extern void func_0026A8B0();
extern void func_0026A8C0();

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
    s32 lines[7] = {4330, 4331, 4332, 4334, 4333, 4335, 4336};

    menu->route = request_audio_resource_on_route(1, lines[menu->choice] | 0x20000, 0);
    set_audio_route_gain(menu->route, D_004960D4[0]);
    set_audio_route_state(menu->route, 0);
}

static inline void show_choice(Menu *menu)
{
    func_002C84A0(menu->text, D_00422978[menu->choice]);
    speak(menu);
    menu->phase = menu->choice + 1;
}

static inline void start_mode(Menu *menu)
{
    switch (menu->choice) {
    case 0:
        func_001F3620(6, 0);
        break;
    case 1:
        func_001F3620(0xE, 0);
        break;
    case 2:
        func_001F3620(0x10, 0);
        break;
    case 3:
        func_001F3620(0x13, 0);
        break;
    case 4:
        func_002F3610();
        func_001F3620(0x16, 0);
        break;
    case 5:
        func_001F3620(0x1C, 0);
        break;
    case 6:
        func_001F3620(0x17, 0);
        break;
    }
}

void func_0026A8D0(Task *task)
{
    Menu *menu = task->menu;

    func_0026A530(menu);
    if (is_pressed(1))
        func_002BD7D0(0x0800000000000000, 3);
    if (is_pressed(0x4000)) {
        play_sound(3);
        start_mode(menu);
        func_00269E20(menu);
        cleanup_audio_routes(menu->route);
        D_0046A5D5[0] = menu->choice;
        if (D_0058664E[0] & 0x4008)
            D_0046A5D6[0] = 0;
        else
            D_0046A5D6[0] = 1;
        func_001F3600(10, 0);
        set_task_callback(task, func_0026A8B0);
        return;
    }
    if (is_pressed(0x1000)) {
        play_sound(5);
        cleanup_audio_routes(menu->route);
        func_002C84A0(menu->text, -1);
        func_00269FD0(menu);
        set_task_callback(task, func_0026A8C0);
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
        show_choice(menu);
        return;
    }
    if (menu->phase == 0) {
        if (get_audio_route_state(menu->route) == 5)
            show_choice(menu);
    }
}
