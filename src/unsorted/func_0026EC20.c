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
extern void func_00294360(void);
extern void set_audio_route_state(s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void cleanup_audio_routes(s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void func_002700B0();
extern void func_00270C10();
static inline void fade_music(s32 time)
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
void func_0026EC20(void *task)
{
    s32 state;
    func_0026F9A0();
    func_0026FAE0();
    state = D_004283D8[D_0042838C->port] & 0x7FFF;
    switch (state) {
    case 4:
        break;
    case 5:
        fade_music(6);
        select_message(D_0042838C->port + 6);
        set_task_callback(task, func_002700B0);
        return;
    case 1:
        fade_music(6);
        select_message(D_0042838C->port + 13);
        set_task_callback(task, func_002700B0);
        return;
    case 2:
    case 3:
        return;
    }
    set_audio_route_state(1, 1);
    fade_music(3);
    func_00294360();
    D_0042838C->unknown_5C = 0;
    set_number(&D_0042838C->panels[2], 10);
    set_numbers(&D_0042838C->panels[3], 50, 49);
    set_number(&D_0042838C->panels[8], 18);
    D_0042838C->panels[7].unknown_10 = -1;
    clear_second(&D_0042838C->panels[6]);
    set_number(&D_0042838C->panels[10], 0);
    set_task_callback(task, func_00270C10);
}
