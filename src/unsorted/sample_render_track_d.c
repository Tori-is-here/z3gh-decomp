#include "m2c_prelude.h"
#include "render_track_keys.h"

typedef struct Color {
    u8 red, green, blue, alpha;
} Color;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Value {
    Vector position;
    Color color;
    s32 mode;
    f32 position_ease, color_ease;
} Value;

typedef struct Track {
    s32 flags;
    u8 unknown_04[4];
    s16 count, length;
    u8 unknown_0C[12];
    Key *keys;
    Value *values;
} Track;

extern void func_0022BCA0(Value *output, const Value *first, const Value *second, f32 ratio);
extern void *memcpy(void *, const void *, u32);

static inline f32 get_time(f32 time, Track *track)
{
    f32 length;

    if (track == NULL || track->keys == NULL)
        return 0.0f;
    if (track->flags & 2) {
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
    output->position = value->position;
    output->color = value->color;
    output->mode = value->mode;
    output->position_ease = value->position_ease;
    output->color_ease = value->color_ease;
}

static inline void set_color(Color *color, u32 value)
{
    u8 bytes[4];

    memcpy(bytes, &value, 4);
    {
        u8 red = bytes[0], green = bytes[1], blue = bytes[2], alpha = bytes[3];

        color->red = red;
        color->green = green;
        color->blue = blue;
        color->alpha = alpha;
    }
}

static inline void interpolate(Value *output, const Value *first, const Value *second, f32 time, s16 start,
                               s16 end)
{
    func_0022BCA0(output, first, second, time / (end - start));
}

void sample_render_track_d(f32 time, Track *track, Value *output, s32 index)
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
                if (track->flags & 2) {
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
        output->position.x = output->position.y = output->position.z = output->position.w = 1.0f;
        set_color(&output->color, 0);
        output->mode = 1;
    }
}
