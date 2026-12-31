#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Panel {
    u8 unknown_000[8];
    void *voice;
    u8 unknown_00C[0xC8];
    f32 unknown_0D4;
    f32 unknown_0D8;
    s32 unknown_0DC;
    s8 started;
    u8 unknown_0E1;
    u8 pads;
    u8 unknown_0E3[0x25];
    s8 state;
    u8 unknown_109[0x17];
    f32 delay;
    s32 route;
} Panel;

typedef struct Task {
    u8 unknown_00[0x30];
    Panel *panel;
} Task;

extern f32 D_0042803C;
extern f32 D_004960D4[];
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_002EE750(Panel *);
extern s32 get_audio_route_state(s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void func_002C84A0(void *, s64);
extern s32 audio_routes_all_report_state_3(s32);
extern void func_002EEC60(Panel *);
extern void func_002EF480(Task *);
extern f32 D_004960D0[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);

inline static void play_sound(s32 route, s32 id)
{
    func_00145200(route, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(route, 0, id, 0);
}

void func_002EF5D0(Task *task)
{
    Panel *panel = task->panel;
    u16 buttons = 0;
    func_002EE750(panel);
    if (panel->delay > 0.0f) {
        panel->delay -= D_0042803C;
        if (panel->delay <= 0.0f) {
            panel->unknown_0DC = 3;
            panel->unknown_0D8 = 0.0f;
            panel->started = 0;
            panel->unknown_0D4 = 5.0f;
            panel->route = request_audio_resource_on_route(1, 0x210AA, 0);
            set_audio_route_gain(panel->route, D_004960D4[0]);
            set_audio_route_state(panel->route, 1);
            func_002C84A0(panel->voice, 20);
        }
        return;
    }
    if (panel->started == 0) {
        if (audio_routes_all_report_state_3(panel->route)) {
            set_audio_route_state(panel->route, 0);
            panel->started = 1;
        }
    }
    if (panel->pads & 1)
        buttons |= D_0058664E[0];
    if (panel->pads & 2)
        buttons |= D_00586706[0];
    if ((get_audio_route_state(panel->route) == 5) || (buttons & 0x5000)) {
        play_sound(1, 13);
        panel->delay = 145.0f;
        panel->state = 5;
        func_002C84A0(panel->voice, -1);
        func_002EEC60(panel);
        set_task_callback(task, func_002EF480);
        return;
    }
}
