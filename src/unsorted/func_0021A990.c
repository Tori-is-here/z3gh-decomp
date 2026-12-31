#include "m2c_prelude.h"

// 3.0.1b95|-O4,p|func_0021A990
#include "m2c_prelude.h"

typedef struct Voice {
    u8 unknown_00[8];
    s32 route;
    s32 state;
    s32 unknown_10;
    s16 unknown_14;
    s16 unknown_16;
    f32 unknown_18;
    u8 unknown_1C[4];
} Voice;

typedef struct Scene {
    u8 unknown_000[0x5C4];
    Voice voices[5];
    Voice announcer;
} Scene;

extern Scene *g_render_data_base;
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern void cleanup_audio_routes(s32);

static inline void reset_voice(Voice *voice)
{
    Voice *target = voice;
    target->state = 0;
    target->unknown_10 = 0;
    target->unknown_14 = -1;
    target->unknown_16 = -1;
    target->unknown_18 = -1.0f;
}

static inline void release_voice(Voice *target)
{
    Voice *voice = target;
    if (voice->route >= 0 && voice->route < 5)
        cleanup_audio_routes(voice->route);
    if (voice->route != 0 && voice->route != 1)
        voice->route = -1;
}

static inline void stop_voice(Voice *voice)
{
    release_voice(voice);
    reset_voice(voice);
}

/* Frees the voice channels whose sound has ended. */
void func_0021A990(void)
{
    s32 i = 0;
    Scene *scene = g_render_data_base;
    u8 *announcer;
    Voice *voice = g_render_data_base->voices;
    for (; i < 5; i++, voice++) {
        if (voice->route >= 0 && voice->route < 5 && voice->state == 3 &&
            audio_routes_all_report_state_0_or_5(voice->route)) {
            if (voice->route >= 0 && voice->route < 5)
                cleanup_audio_routes(voice->route);
            if (voice->route && voice->route != 1)
                voice->route = -1;
            reset_voice(voice);
        }
    }

    announcer = (u8 *)&scene->announcer;
    i = ((Voice *)announcer)->route;
    if (i >= 0 && i < 5 && ((Voice *)announcer)->state == 3 && audio_routes_all_report_state_0_or_5(i))
        stop_voice((Voice *)announcer);
}
