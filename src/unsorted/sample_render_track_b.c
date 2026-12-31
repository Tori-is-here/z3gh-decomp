#include "m2c_prelude.h"
#include "render_track_keys.h"

typedef struct Value {
    s32 unknown_00, unknown_04;
    f32 ease;
    s32 unknown_0C;
    f32 vector[4];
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
        s32 length = track->length;
        s32 whole = time;
        s32 frame = whole % length;
        f32 fraction = time - (f32)whole;

        return (f32)frame + fraction;
    }
    length = track->length;
    if (time >= length)
        return length;
    return time;
}

static inline void copy_vector(f32 *output, const f32 *vector)
{
    asm volatile {
        lqc2 vf1, 0(vector)
        sqc2 vf1, 0(output)
    }
}

static inline void blend_vectors(f32 *output, const f32 *first, const f32 *second, f32 ratio)
{
    s32 bits;

    asm volatile {
        lqc2 vf1, 0(first)
        lqc2 vf2, 0(second)
        mfc1 bits, ratio
        qmtc2.ni bits, vf3
        vsub.xyzw vf2, vf2, vf1
        vaddax.xyzw ACC, vf1, vf0x
        vmaddx.xyzw vf2, vf2, vf3x
        sqc2 vf2, 0(output)
    }
}

static inline f32 get_ratio(f32 time, s16 start, s16 end)
{
    return time / (end - start);
}

void sample_render_track_b(f32 time, Track *track, Value *output, s32 index)
{
    Key *key;
    Value *value;
    f32 elapsed;
    f32 frame;

    if (track != NULL && track->keys != NULL) {
        frame = get_time(time, track);
        if (index < 0) {
            if (frame == (f32)track->length)
                index = track->count - 1;
            else
                index = find_render_track_key_index(frame, track->keys, track->count, -1);
        }
        key = &track->keys[index];
        value = &track->values[index];
        switch (key->kind) {
        case 0:
            output->unknown_00 = value->unknown_00;
            output->unknown_04 = value->unknown_04;
            copy_vector(output->vector, value->vector);
            break;
        case 1:
            elapsed = frame - key->frame;
            output->unknown_00 = value->unknown_00;
            output->unknown_04 = value->unknown_04;
            if (index == track->count - 1) {
                if (track->flags & 1) {
                    if (track->length - frame < 0.00001f)
                        copy_vector(output->vector, track->values->vector);
                    else {
                        f32 ratio = get_ratio(elapsed, key->frame, track->length);
                        blend_vectors(output->vector, value->vector, track->values->vector,
                                      ratio * value->ease + (1.0f - value->ease) * (ratio * ratio));
                    }
                } else {
                    copy_vector(output->vector, value->vector);
                }
            } else {
                if (key[1].frame - frame < 0.00001f)
                    copy_vector(output->vector, value[1].vector);
                else {
                    f32 ratio = get_ratio(elapsed, key->frame, key[1].frame);
                    blend_vectors(output->vector, value->vector, value[1].vector,
                                  ratio * value->ease + (1.0f - value->ease) * (ratio * ratio));
                }
            }
            break;
        case 2:
        case 3:
            break;
        }
    } else {
        output->unknown_00 = -1;
        output->unknown_04 = 5;
    }
}
