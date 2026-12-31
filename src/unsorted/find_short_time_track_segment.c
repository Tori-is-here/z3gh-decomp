#include "m2c_prelude.h"

typedef struct Key {
    s16 time;
    s8 value;
    s8 selector;
} Key;

typedef struct Track {
    s32 unknown_00;
    s32 count;
    s32 unknown_08;
    Key *keys;
} Track;

s32 find_short_time_track_segment(f32 time, Track *track, s32 cursor)
{
    s32 index;

    if (time < 1.0f)
        return 0;
    if (cursor == -1) {
        s32 middle = track->count >> 1;

        index = (track->count + 1) >> 1;
        while (index > 1) {
            if (track->keys[middle].time <= time)
                middle += index >> 1;
            else
                middle -= index >> 1;
            index = (index + 1) >> 1;
        }
        if (track->keys[middle].time <= time)
            index = middle;
        else
            index = middle - 1;
    } else {
        for (;;) {
            Key *key = &track->keys[cursor];

            if (key[0].time <= time) {
                if (key[1].time > time) {
                    index = cursor;
                    break;
                }
                cursor++;
            } else {
                cursor--;
            }
            if (cursor < 1) {
                index = 0;
                break;
            }
            if (cursor >= track->count - 1) {
                index = track->count - 1;
                break;
            }
        }
    }
    return index;
}
