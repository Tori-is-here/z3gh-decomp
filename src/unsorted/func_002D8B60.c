#include "m2c_prelude.h"

typedef struct Voice {
    u8 unknown_00[8];
    void *face;
    u8 unknown_0C[0x30];
    f32 delay;
    f32 time;
    s32 line;
    s8 is_stopped;
    u8 unknown_49[6];
    u8 expression;
    u8 unknown_50[4];
    s32 route;
    u8 has_spoken;
} Voice;
extern f32 D_004960D4[];
extern s32 get_audio_route_state(s32);
extern s32 audio_routes_all_report_state_3(s32);
extern void set_audio_route_state(s32, s32);
extern u32 advance_pseudorandom_state(s32);
extern void func_002C84A0(void *, u8);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);

static inline void start_line(Voice *voice, s32 number)
{
    u32 lines[2] = {4253, 4254};

    voice->line = number + 3;
    voice->time = 0;
    voice->route = request_audio_resource_on_route(1, lines[number] | 0x20000, 0);
    set_audio_route_gain(voice->route, D_004960D4[0]);
    set_audio_route_state(voice->route, 1);
    voice->is_stopped = 0;
}

void func_002D8B60(Voice *voice, s32 is_forced)
{
    if (voice->is_stopped == 0 && audio_routes_all_report_state_3(voice->route)) {
        set_audio_route_state(voice->route, 0);
        voice->is_stopped = 1;
    }
    if (voice->has_spoken == 0) {
        s32 number;

        if (!(u8)is_forced && get_audio_route_state(voice->route) != 5)
            return;
        number = advance_pseudorandom_state(0x20) & 1;

        voice->expression = number + 7;
        func_002C84A0(voice->face, voice->expression);
        start_line(voice, number);
        voice->delay = 5.0f;
        voice->has_spoken = 1;
    }
}
