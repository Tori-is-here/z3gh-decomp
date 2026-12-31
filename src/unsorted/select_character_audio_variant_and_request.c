#include "m2c_prelude.h"

typedef struct Voice {
    f32 volume;
    f32 gain;
    s32 route;
    s32 state;
    s32 flags;
    s32 id;
} Voice;

typedef struct Entry {
    s32 count;
    s32 ids[3];
} Entry;

extern u8 *g_render_data_base;
extern Entry D_00421340[][14];
extern s32 rand_001274D8(void);
extern void set_audio_route_state(s32, s32);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, s32, s32);

static inline void start_voice(Voice *voice, s32 id)
{
    voice->flags |= 2;
    voice->id = id;
    voice->route = request_audio_resource_on_route(-1, id | 0x20000, -3);
    if (voice->route >= 0 && voice->route < 5) {
        set_audio_route_state(voice->route, 1);
        voice->state = 2;
    }
}

static inline void stop_voice(Voice *voice)
{
    if (voice->state == 1 || voice->state == 2) {
        if (voice->route >= 0 && voice->route < 5) {
            set_audio_route_state(voice->route, 0);
            voice->state = 3;
        }
    }
}

static inline void set_volume(Voice *voice, f32 volume)
{
    voice->volume = volume;
    if (voice->route >= 0 && voice->route < 5)
        set_audio_route_gain(voice->route, voice->volume * voice->gain);
}

s32 select_character_audio_variant_and_request(s32 group, s32 variant)
{
    u8 *scene = g_render_data_base;
    Voice *voice = (Voice *)(scene + 0x664);
    Entry *entry;
    s32 id;

    if (group < 0 || group >= 14)
        return -1;
    entry = &D_00421340[*(s16 *)(scene + 0x7E2)][group];
    if (entry->count <= 0)
        return -1;
    if (variant >= entry->count)
        variant = entry->count - 1;
    else if (!(variant > -1))
        variant = rand_001274D8() % entry->count;
    id = entry->ids[variant];
    if (id != -1)
        start_voice(voice, id);
    stop_voice(voice);
    set_volume(voice, 1.0f);
    return variant;
}
