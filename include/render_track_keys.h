#ifndef DBZ_RENDER_TRACK_KEYS_H
#define DBZ_RENDER_TRACK_KEYS_H

#include "m2c_prelude.h"

typedef struct Key {
    s16 frame, kind;
} Key;

/* The last key at or before the given time. An index of -1 searches all keys;
 * any other index is where the search starts.
 *
 * In the original this is a static function in the same file as the four track
 * samplers: they rely on the registers that it leaves alone, so each of them
 * has to be compiled together with it. */
static s32 find_render_track_key_index(f32 time, const Key *keys, s32 count, s32 index)
{
    s32 frame;

    if (time < 1.0f)
        return 0;
    frame = time;
    if (index == -1) {
        s32 step = (count + 1) >> 1;

        index = count >> 1;
        while (step > 1) {
            if (keys[index].frame <= frame)
                index += step >> 1;
            else
                index -= step >> 1;
            step = (step + 1) >> 1;
        }
        if (keys[index].frame > frame)
            index--;
    } else {
        for (;;) {
            const Key *key = &keys[index];

            if (key[0].frame <= frame) {
                if (key[1].frame > frame)
                    break;
                index++;
            } else {
                index--;
            }
            if (index <= 0) {
                index = 0;
                break;
            }
            if (index >= count - 1) {
                index = count - 1;
                break;
            }
        }
    }
    return index;
}

#endif
