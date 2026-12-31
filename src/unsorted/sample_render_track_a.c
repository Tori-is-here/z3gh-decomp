#include "m2c_prelude.h"
#include "render_track_keys.h"

typedef struct Tint {
    f32 red, green, blue;
} Tint;

typedef struct Value {
    f32 x, y, z;
    f32 position_ease, scale_ease;
    Tint tint;
} Value;

typedef struct Track {
    s32 flags;
    s16 count, length;
    u8 unknown_08[8];
    Key *keys;
    Value *values;
} Track;

static inline f32 get_time(f32 time, Track *track)
{
    f32 length;

    if (track == NULL || track->keys == NULL)
        return 0.0f;
    if (track->flags & 1) {
        s32 whole = time;

        return (f32)(whole % track->length) + (time - (f32)whole);
    }
    length = track->length;
    if (time >= length)
        return length;
    return time;
}

static inline s32 get_index(f32 time, Track *track, s32 index)
{
    if (index >= 0)
        return index;
    if (time == (f32)track->length)
        return track->count - 1;
    return find_render_track_key_index(time, track->keys, track->count, -1);
}

static inline void copy_value(Value *output, const Value *value)
{
    output->x = value->x;
    output->y = value->y;
    output->z = value->z;
    output->position_ease = value->position_ease;
    output->scale_ease = value->scale_ease;
    output->tint = value->tint;
}

static inline f32 apply_ease(f32 ratio, f32 ease)
{
    return ratio * ease + (1.0f - ease) * (ratio * ratio);
}

static inline f32 blend(f32 first, f32 second, f32 ratio)
{
    return (1.0f - ratio) * first + ratio * second;
}

static inline void interpolate(Value *output, const Value *first, const Value *second, f32 time, s16 start,
                               s16 end)
{
    f32 ratio = time / (end - start);
    f32 position = ratio * first->position_ease + (1.0f - first->position_ease) * (ratio * ratio);
    f32 scale;

    output->x = blend(first->x, second->x, position);
    output->y = blend(first->y, second->y, position);
    scale = ratio * first->scale_ease + (1.0f - first->scale_ease) * (ratio * ratio);
    output->z = blend(first->z, second->z, scale);
}

void sample_render_track_a(f32 time, Track *track, Value *output, s32 index)
{
    Key *key;
    Value *value;
    f32 elapsed;
    f32 frame;

    if (track != NULL && track->keys != NULL) {
        frame = get_time(time, track);
        index = get_index(frame, track, index);
        key = &track->keys[index];
        value = &track->values[index];
        switch (key->kind) {
        case 0:
            copy_value(output, value);
            break;
        case 1:
            elapsed = frame - key->frame;
            if (elapsed < 0.00001f) {
                copy_value(output, value);
            } else if (index == track->count - 1) {
                if (track->flags & 1) {
                    if (track->length - frame < 0.00001f)
                        copy_value(output, track->values);
                    else
                        interpolate(output, value, track->values, elapsed, key->frame, track->length);
                } else {
                    copy_value(output, value);
                }
            } else {
                if (key[1].frame - frame < 0.00001f)
                    copy_value(output, value + 1);
                else
                    interpolate(output, value, value + 1, elapsed, key->frame, key[1].frame);
            }
            break;
        case 2:
        case 3:
            break;
        }
    } else {
        output->z = 0.0f;
        output->y = output->x = 1.0f;
    }
}
