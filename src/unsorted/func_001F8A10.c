#include "m2c_prelude.h"

typedef struct Joint { u8 unknown_00[0x30]; s32 keys[3]; s32 unknown_3C; } Joint;
typedef struct Track { s32 key; s32 unknown_04; f32 time; f32 previous; Joint *joints; } Track;
typedef struct Object { u8 unknown_000[0x418]; s32 count; Track track; } Object;
typedef struct Motion { Object *object; f32 time; s32 bank; s32 unknown_0C; s32 index; s32 unknown_14; s32 is_started; f32 blend; } Motion;
typedef struct Work { u8 unknown_00[8]; Motion *motion; } Work;
extern void apply_render_parameter_pair_if_second_nonzero(Object *, f32, f32);
static inline void set_track(Object *object, s32 key)
{
    Track *track = &object->track;
    s32 i;
    if (track->key != key) {
        for (i = 0; i < object->count; i++) {
            track->joints[i].keys[0] = -1;
            track->joints[i].keys[1] = -1;
            track->joints[i].keys[2] = -1;
        }
        track->previous = -1.0f;
    }
    track->key = key;
}
void func_001F8A10(Work *work)
{
    Motion *motion = work->motion;
    if (motion != 0) {
        motion->is_started = 1;
        set_track(motion->object, ((motion->bank + 1) << 16) | motion->index);
        motion->object->track.time = motion->time;
        apply_render_parameter_pair_if_second_nonzero(motion->object, 0.0f, motion->blend);
    }
}
