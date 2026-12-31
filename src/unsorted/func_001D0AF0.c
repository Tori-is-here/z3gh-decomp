#include "m2c_prelude.h"

typedef struct List7 {
    s16 count;
    s16 values[7];
} List7;

typedef struct Single {
    s16 count;
    s16 value;
} Single;

typedef struct State {
    u8 unknown_000[0x1C8];
    List7 unknown_1C8;
    Single unknown_1D8;
    List7 unknown_1DC;
    List7 unknown_1EC;
    List7 unknown_1FC;
    s32 word_count;
    s32 words[7];
    List7 unknown_22C;
    Single unknown_23C;
    Single unknown_240;
    f32 unknown_244;
} State;

typedef struct Event {
    u32 kind;
    s32 value;
} Event;

typedef struct Key {
    u16 time;
    u16 unknown_02;
    Event event;
    u32 unknown_0C;
} Key;

typedef struct Track {
    s16 unknown_00;
    s16 count;
    Key *keys;
} Track;

extern State *g_current_character_animation_event_records;

static inline f32 key_time(Key *key)
{
    u32 time = key->time;

    return time;
}

/* Copies the animation events between two times to the lists of the current character. */
void func_001D0AF0(Track *track, f32 start, f32 end)
{
    State *state = g_current_character_animation_event_records;
    s32 count = track->count;
    s32 i = 0;

    while (i < count && key_time(&track->keys[i]) <= start)
        i++;
    if (i >= count)
        return;
    while (i < track->count && key_time(&track->keys[i]) <= end) {
        Event *event = &track->keys[i].event;
        switch (event->kind) {
        case 0:
            if (state->unknown_1C8.count < 7) {
                state->unknown_1C8.values[state->unknown_1C8.count] = event->value;
                state->unknown_1C8.count++;
            }
            break;
        case 3:
            if (state->unknown_1D8.count <= 0) {
                state->unknown_1D8.value = event->value;
                state->unknown_1D8.count++;
            }
            break;
        case 1:
            if (state->unknown_1DC.count < 7) {
                state->unknown_1DC.values[state->unknown_1DC.count] = event->value;
                state->unknown_1DC.count++;
            }
            break;
        case 2:
            if (state->unknown_1EC.count < 7) {
                state->unknown_1EC.values[state->unknown_1EC.count] = event->value;
                state->unknown_1EC.count++;
            }
            break;
        case 4:
            if (state->unknown_1FC.count < 7) {
                state->unknown_1FC.values[state->unknown_1FC.count] = event->value;
                state->unknown_1FC.count++;
            }
            break;
        case 5:
            if (state->word_count < 7) {
                state->words[state->word_count] = event->value;
                state->word_count++;
            }
            break;
        case 6:
            if (state->unknown_22C.count < 7) {
                state->unknown_22C.values[state->unknown_22C.count] = event->value;
                state->unknown_22C.count++;
            }
            break;
        case 7:
            if (state->unknown_23C.count <= 0) {
                state->unknown_23C.value = event->value;
                state->unknown_23C.count++;
            }
            break;
        case 8:
            if (state->unknown_240.count <= 0) {
                state->unknown_240.value = event->value;
                state->unknown_240.count++;
            }
            break;
        case 9:
            state->unknown_244 = event->value / 10.0f;
            break;
        }
        i++;
    }
}
