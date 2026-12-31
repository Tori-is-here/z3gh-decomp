#include "m2c_prelude.h"
#include "tcb_scheduler.h"
typedef struct FadeTask FadeTask;

typedef struct {
    f32 volume;
    f32 gain;
    s32 route;
    s32 state;
    u32 flags;
    s32 number;
    f32 unknown18;
    FadeTask *task;
} Voice;

struct FadeTask {
    u8 unknown00[0x30];
    Voice *voice;
    f32 start;
    f32 target;
    f32 elapsed;
    f32 duration;
};

typedef struct {
    u8 unknown000[0x5C4];
    Voice voices[6];
    s32 current;
} RenderData;

extern RenderData *g_render_data_base;
extern char D_004219E8[];
extern void func_0021A7F0();
extern void set_audio_route_state(s32, s8);
extern s32 request_audio_resource_on_route(s32, u32, s32);

static inline void fade_voice(Voice *voice, f32 target, f32 duration)
{
    FadeTask *task;

    if (voice->task != 0)
        task = voice->task;
    else
        task = (FadeTask *)register_tcb((u32)func_0021A7F0, 0, 0x4080, 0x20, 0x800002, D_004219E8);
    task->voice = voice;
    task->start = voice->volume;
    task->target = target;
    task->elapsed = 0.0f;
    task->duration = duration;
    voice->task = task;
}

static inline s32 is_playing(Voice *voice, s32 number)
{
    if (voice->flags & 2) {
        if (voice->number != number)
            return 0;
        return 1;
    }
    return 0;
}

static inline void request_voice(Voice *voice, s32 number)
{
    s32 route = voice->route;

    if (number != -1) {
        voice->flags |= 2;
        voice->number = number;
        voice->route = request_audio_resource_on_route(route, number | 0x20000, -3);
        if (voice->route >= 0 && voice->route < 5) {
            set_audio_route_state(voice->route, 1);
            voice->state = 2;
        }
    }
}

static inline void start_voice(Voice *voice)
{
    if ((u32)(voice->state - 1) < 2 && voice->route >= 0 && voice->route < 5) {
        set_audio_route_state(voice->route, 0);
        voice->state = 3;
    }
}

void func_0021B0B0(s32 number)
{
    RenderData *data = g_render_data_base;

    if (number == -1) {
        data = g_render_data_base;
        if (data->current > -1) {
            fade_voice(&data->voices[data->current], 0.0f, 120.0f);
            data->current = -1;
        }
        return;
    }
    if (data->current <= -1) {
        Voice *voice = &data->voices[0];
        request_voice(voice, number);
        start_voice(voice);
        voice->flags |= 4;
        if (voice->volume < 1.0f)
            fade_voice(voice, 1.0f, 120.0f);
        data->current = 0;
        return;
    }
    {
        Voice *next;
        Voice *old;
        if (is_playing(&data->voices[data->current], number))
            return;
        if (data->current == 0) {
            old = &data->voices[0];
            next = &data->voices[1];
            data->current = 1;
        } else {
            old = &data->voices[1];
            next = &data->voices[0];
            data->current = 0;
        }
        fade_voice(next, 1.0f, 120.0f);
        fade_voice(old, 0.0f, 120.0f);
        request_voice(next, number);
        next->flags |= 4;
    }
}
