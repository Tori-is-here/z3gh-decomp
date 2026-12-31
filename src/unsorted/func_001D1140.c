#include "m2c_prelude.h"
typedef struct Key { u16 time; u16 unknown_02; f32 value; u8 unknown_08[8]; } Key;
typedef struct Track { s16 unknown_00; s16 count; Key *keys; } Track;
extern u8 *g_current_character_animation_event_records;
static inline f32 key_time(Key *key)
{
    u32 time = key->time;

    return time;
}
void func_001D1140(Track *track, f32 start, f32 end)
{
    s32 count = track->count;
    s32 i;

    i = 0;
    while (i < count && key_time(&track->keys[i]) <= start)
        i++;
    if (i >= count)
        return;
    while (i < track->count && key_time(&track->keys[i]) <= end) {
        *(f32 *)(g_current_character_animation_event_records + 0x1B8) = track->keys[i].value;
        i++;
    }
}
