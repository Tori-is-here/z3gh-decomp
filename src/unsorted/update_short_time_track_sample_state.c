#include "m2c_prelude.h"
typedef struct Key { s16 time; s8 value; s8 selector; } Key;
typedef struct Track { s32 unknown_00; s32 key_count; s32 unknown_08; Key *keys; } Track;
typedef struct Group { u8 unknown_00[0x18]; Track *tracks; } Group;
typedef struct SampleState {
    u8 unknown_00[8];
    s32 selector_count;
    Group *groups[16];
    s8 previous_selector;
    s8 selector;
    s8 previous_value;
    s8 value;
    s32 key_index;
    f32 previous_time;
    s32 packed_track;
    f32 time;
} SampleState;
extern s32 find_short_time_track_segment(f32, Track *, s32);
static inline Track *get_track(SampleState *state, s32 packed_track)
{
    s32 group = (packed_track >> 16) - 1;

    return &state->groups[group]->tracks[packed_track & 0xFFFF];
}
static inline s32 find_key(SampleState *state, f32 time, Track *track)
{
    s32 count = track->key_count;

    if (track->keys[count - 1].time - 1 <= time)
        return count - 1;
    return find_short_time_track_segment(time, track, state->key_index);
}
void update_short_time_track_sample_state(SampleState *state)
{
    f32 time = state->time;
    s32 packed_track = state->packed_track;
    Track *track;
    Key *key;
    s32 index;
    s32 selector;
    s32 value;

    if (time == state->previous_time)
        return;
    state->previous_time = time;
    track = get_track(state, packed_track);
    index = find_key(state, time, track);
    if (index == state->key_index)
        return;
    state->key_index = index;
    key = &track->keys[index];
    selector = key->selector < state->selector_count ? key->selector : state->selector_count - 1;
    value = key->value;
    state->previous_selector = state->selector;
    state->previous_value = state->value;
    state->selector = selector;
    state->value = value;
}
