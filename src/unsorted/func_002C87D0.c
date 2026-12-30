#include "m2c_prelude.h"

extern f32 D_004960D4[];
extern s32 get_audio_route_state(s32);
extern s32 audio_routes_all_report_state_3(s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
typedef struct Music {
    u8 unknown_00[0xB0];
    f32 step;
    f32 time;
    s32 state;
    s8 started;
    u8 unknown_BD[0x1F];
    s32 route;
    u8 requested;
} Music;
void func_002C87D0(Music *music, s32 force)
{
    if (!music->started) {
        if (audio_routes_all_report_state_3(music->route)) {
            set_audio_route_state(music->route, 0);
            music->started = 1;
        }
    }
    if (music->requested)
        return;
    if (!(u8)force && get_audio_route_state(music->route) != 5)
        return;
    {
        music->state = 3;
        music->time = 0;
        music->route = request_audio_resource_on_route(1, 0x2112B, 0);
        set_audio_route_gain(music->route, *D_004960D4);
        set_audio_route_state(music->route, 1);
        music->started = 0;
        music->step = 5.0f;
        music->requested = 1;
    }
}
