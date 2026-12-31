#include "m2c_prelude.h"
#include "render_track_keys.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Value {
    Vector position;
    f32 ease;
    f32 unknown_14[3];
} Value;

typedef struct Track {
    s32 flags;
    u8 unknown_04[4];
    s16 count, length;
    u8 unknown_0C[12];
    Key *keys;
    Value *values;
} Track;

static inline f32 get_time(f32 time, Track *track)
{
    f32 length;

    if (track == NULL || track->keys == NULL)
        return 0.0f;
    if (track->flags & 2) {
        s32 length = track->length;
        s32 whole = time;
        s32 left = whole % length;
        f32 start = whole;
        f32 rest = time - start;

        return (f32)left + rest;
    }
    length = track->length;
    if (time >= length)
        return length;
    return time;
}

static inline void copy_value(Value *output, const Value *value)
{
    output->position.x = value->position.x;
    output->position.y = value->position.y;
    output->position.z = value->position.z;
    output->position.w = value->position.w;
}

static inline f32 get_ratio(f32 time, s16 start, s16 end)
{
    return time / (end - start);
}

static inline f32 apply_ease(f32 ratio, f32 ease)
{
    return ratio * ease + (1.0f - ease) * (ratio * ratio);
}

static inline void blend_positions(void *output, const void *first, const void *second, f32 ratio)
{
    s32 bits;

    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, ratio
        qmtc2.ni bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(output)
    }
}

/* A Catmull-Rom spline through four values. */
static inline void follow_curve(Value *output, const Value *previous, const Value *first, const Value *second,
                                const Value *next, f32 ratio)
{
    f32 square = ratio * ratio;
    f32 cube = square * ratio;
    f32 previous_weight = square + -0.5f * (cube + ratio);
    f32 first_weight = 1.0f + (1.5f * cube - 2.5f * square);
    f32 second_weight = -1.5f * cube + 2.0f * square + 0.5f * ratio;
    f32 next_weight = 0.5f * (cube - square);
    output->position.x = previous->position.x * previous_weight + first->position.x * first_weight +
                         second->position.x * second_weight + next->position.x * next_weight;
    output->position.y = previous->position.y * previous_weight + first->position.y * first_weight +
                         second->position.y * second_weight + next->position.y * next_weight;
    output->position.z = previous->position.z * previous_weight + first->position.z * first_weight +
                         second->position.z * second_weight + next->position.z * next_weight;
    output->position.w = 1.0f;
}

void sample_render_track_c(f32 time, Track *track, Value *output, s32 index)
{
    Key *key;
    Value *value;
    f32 elapsed;
    f32 frame;
    Value *values;
    s16 start;

    if (track != NULL && track->keys != NULL) {
        frame = get_time(time, track);
        if (index < 0) {
            if (frame == (f32)track->length)
                index = track->count - 1;
            else
                index = find_render_track_key_index(frame, track->keys, track->count, -1);
        }
        key = &track->keys[index];
        values = track->values;
        value = &values[index];
        start = key->frame;
        elapsed = frame - start;
        switch (key->kind) {
        case 0:
            vu_copy(output, value);
            break;
        case 1:
            if (elapsed < 0.00001f) {
                vu_copy(output, value);
            } else if (index == track->count - 1) {
                if (track->flags & 2) {
                    if (track->length - frame < 0.00001f)
                        copy_value(output, values);
                    else {
                        f32 ratio = get_ratio(elapsed, start, track->length);

                        blend_positions(output, value, values, apply_ease(ratio, value->ease));
                    }
                } else {
                    copy_value(output, value);
                }
            } else {
                if (key[1].frame - frame < 0.00001f)
                    copy_value(output, value + 1);
                else {
                    f32 ratio = get_ratio(elapsed, start, key[1].frame);

                    blend_positions(output, value, value + 1, apply_ease(ratio, value->ease));
                }
            }
            break;
        case 2:
            if (elapsed < 0.00001f) {
                vu_copy(output, value);
            } else if (index == track->count - 1) {
                if (track->flags & 2) {
                    if (track->length - frame < 0.00001f) {
                        copy_value(output, values);
                    } else {
                        f32 ratio = get_ratio(elapsed, start, track->length);
                        Value *previous = index != 0 ? value - 1 : value;

                        follow_curve(output, previous, value, values, values + 1,
                                     apply_ease(ratio, value->ease));
                    }
                } else {
                    copy_value(output, value);
                }
            } else {
                if (key[1].frame - frame < 0.00001f) {
                    copy_value(output, value + 1);
                } else {
                    f32 ratio = get_ratio(elapsed, start, key[1].frame);
                    Value *previous;
                    Value *next;

                    if (track->flags & 2) {
                        previous = index != 0 ? value - 1 : &values[track->count - 1];
                        next = index == track->count - 2 ? values : value + 2;
                    } else {
                        previous = index != 0 ? value - 1 : value;
                        next = index == track->count - 2 ? value + 1 : value + 2;
                    }
                    follow_curve(output, previous, value, value + 1, next, apply_ease(ratio, value->ease));
                }
            }
            break;
        case 3:
            break;
        }
    } else {
        vu_clear(output);
    }
}
