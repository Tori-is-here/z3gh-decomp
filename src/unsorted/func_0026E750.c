#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Panel {
    s32 number;
    s32 unknown_04;
    s32 time;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14[7];
} Panel;

typedef struct Menu {
    u8 unknown_00[0x50];
    s32 port;
    u8 unknown_54[8];
    s8 unknown_5C;
    u8 unknown_5D[3];
    Panel panels[12];
} Menu;

extern Menu *D_0042838C;
extern s32 D_004283D8[2];
extern f32 D_004960D0[];
extern f32 D_004960D4[];
extern s32 D_0040BD70[];
extern void func_0026F9A0(void);
extern void func_0026FAE0(void);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_0027F150(void);
extern void func_00294360(void);
extern void set_audio_route_state(s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void cleanup_audio_routes(s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void func_002700B0();
extern void func_00270AE0();

static inline void play_sound(s32 time)
{
    func_00145200(0, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f))
        func_00145040(0, 0, time, 0);
}

static inline void set_number(Panel *panel, s32 number)
{
    panel->number = number;
    panel->time = 0;
}

static inline void set_numbers(Panel *panel, s32 first, s32 second)
{
    panel->number = first;
    panel->unknown_10 = second;
    panel->time = 0;
}

static inline void restart_number(Panel *panel, s32 number)
{
    panel->number = number;
    panel->time = 0;
    panel->unknown_14[0] = 0;
}

static inline void show_panel(Panel *panel)
{
    panel->unknown_0C = 1;
    panel->time = 0;
}

static inline void clear_second(Panel *panel)
{
    panel->unknown_10 = -1;
    panel->time = 0;
}

static inline void play_voice(s32 voice)
{
    cleanup_audio_routes(1);
    set_audio_route_gain(1, *D_004960D4);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, voice | 0x20000, 0);
}

static inline void set_second(Panel *panel, s32 number)
{
    if (number < 0)
        panel->unknown_10 = -1;
    else
        panel->unknown_10 = number;
}

static inline void set_first(Panel *panel, s32 number)
{
    s32 shown = number;
    if (number != 0)
        shown = -1;
    panel->unknown_10 = shown;
    panel->time = 0;
}

static inline void select_message(s32 number)
{
    set_second(&D_0042838C->panels[7], number);
    set_first(&D_0042838C->panels[6], number);
    if (number >= 0)
        play_voice(D_0040BD70[number]);
}

static inline void start_message(void *task)
{
    play_sound(6);
    select_message(5);
    set_task_callback(task, func_002700B0);
}

void func_0026E750(void *task)
{
    func_0026F9A0();
    func_0026FAE0();
    switch (D_004283D8[0] & 0x7FFF) {
    case 4:
        break;
    case 5:
        start_message(task);
        return;
    case 1:
        start_message(task);
        return;
    case 2:
    case 3:
        return;
    default:
        return;
    }
    switch (D_004283D8[1] & 0x7FFF) {
    case 4:
        break;
    case 5:
        start_message(task);
        return;
    case 1:
        start_message(task);
        return;
    case 2:
    case 3:
        return;
    default:
        return;
    }
    set_audio_route_state(1, 1);
    play_sound(3);
    func_00294360();
    func_0027F150();
    set_number(&D_0042838C->panels[2], 9);
    set_number(&D_0042838C->panels[1], 3);
    set_numbers(&D_0042838C->panels[3], 48, 49);
    restart_number(&D_0042838C->panels[4], 14);
    show_panel(&D_0042838C->panels[5]);
    D_0042838C->panels[6].unknown_10 = -1;
    set_number(&D_0042838C->panels[7], 15);
    D_0042838C->panels[7].unknown_10 = -1;
    clear_second(&D_0042838C->panels[6]);
    set_number(&D_0042838C->panels[8], 18);
    set_task_callback(task, func_00270AE0);
}
