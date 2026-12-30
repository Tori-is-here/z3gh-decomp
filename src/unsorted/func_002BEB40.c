#include "m2c_prelude.h"

typedef struct Announcer { u8 unknown_00[0x5C]; f32 step; f32 time; s32 state; s8 started; u8 unknown_69[3]; s32 route; u8 phase; u8 round; u8 side; } Announcer;
extern f32 D_004960D4[];
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
void func_002BEB40(Announcer *announcer)
{
    s32 base = 0;
    s32 first[2] = {0x111D, 0x111E};
    s32 second[12] = {0x111F, 0x1120, 0x1121, 0x1122, 0x1123, 0x1124, 0x1125, 0x1126, 0x1127, 0x1128, 0x1129, 0x112A};
    s32 line;

    if (announcer->round < 3) {
        line = first[announcer->side];
    } else {
        base = 3;
        line = second[announcer->side];
    }
    if (announcer->round < 3)
        announcer->state = announcer->side + 1;
    else
        announcer->state = announcer->side + 3;
    announcer->time = 0;
    announcer->route = request_audio_resource_on_route(1, line | 0x20000, 0);
    set_audio_route_gain(announcer->route, *D_004960D4);
    set_audio_route_state(announcer->route, 1);
    announcer->step = 5.0f;
    announcer->started = 0;
    announcer->phase = announcer->side + base + 1;
}
