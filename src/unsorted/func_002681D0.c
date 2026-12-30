#include "m2c_prelude.h"

typedef struct Work { u8 unknown_00[0x38]; f32 step; s32 time; s32 state; s8 started; u8 round; u8 unknown_46[0x1E]; void *owner; s32 route; u8 phase; } Work;
extern s32 audio_routes_all_report_state_3(s32);
extern void set_audio_route_state(s32, s32);
extern s32 get_audio_route_state(s32);
extern void func_002C84A0(void *, s16);
extern s32 request_audio_resource_on_route(s32, u32, s32);
void func_002681D0(Work *work)
{
    if (!work->started && audio_routes_all_report_state_3(work->route)) {
        set_audio_route_state(work->route, 0);
        work->started = 1;
    }
    if (work->phase == 1) {
        if (get_audio_route_state(work->route) == 5) {
            func_002C84A0(work->owner, work->round + 1);
            {
                s32 lines[3] = {0x10F2, 0x10F3, 0x10F4};

                work->time = 0;
                work->state = work->round + 1;
                work->route = request_audio_resource_on_route(1, lines[work->round] | 0x20000, 0);
            }
            work->phase = (work->round + 1) * 2;
            set_audio_route_state(work->route, 1);
            work->started = 0;
            work->step = 5.0f;
            return;
        }
    }
    if (work->phase & 1)
        return;
    if (get_audio_route_state(work->route) != 5)
        return;
    {
        {
            s32 lines[4] = {0x10F5, 0x10F6, 0x10F7, 0x10F8};

            work->route = request_audio_resource_on_route(1, lines[work->phase >> 1] | 0x20000, 0);
            work->phase++;
        }
    }
}
