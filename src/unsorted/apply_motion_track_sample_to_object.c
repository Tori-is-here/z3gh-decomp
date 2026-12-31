#include "m2c_prelude.h"

typedef struct Joint {
    u8 unknown_00[0x30];
    s32 cached[3];
    u8 unknown_3C[4];
} Joint;

typedef struct Clip {
    u8 unknown_00[8];
    s32 length;
    u8 unknown_0C[4];
} Clip;

typedef struct Bank {
    u8 unknown_00[0x14];
    Clip *clips;
} Bank;

typedef struct Slot {
    s32 key;
    u8 unknown_04[4];
    f32 length;
    f32 time;
    Joint *joints;
} Slot;

typedef struct Object {
    u8 unknown_000[0x418];
    s32 joint_count;
    Slot slot;
    u8 unknown_430[0x3C];
    Bank *banks[1];
} Object;

typedef struct Track {
    Object *object;
    s32 bank;
    u8 unknown_08[0x44];
    s8 last_group;
    s8 group;
    s8 last_clip;
    s8 clip;
} Track;

extern void apply_motion_object_blend(Object *, f32, f32);
extern void update_motion_parameter_sets(Object *, s32);

static inline void select_clip(Object *object, s32 index, s32 key)
{
    Slot *slot = &object->slot;
    s32 i;
    s32 bank;
    if (slot->key != key) {
        for (i = 0; i < object->joint_count; i++) {
            slot->joints[i].cached[0] = -1;
            slot->joints[i].cached[1] = -1;
            slot->joints[i].cached[2] = -1;
        }
        slot->time = -1.0f;
    }
    slot->key = key;
    bank = key >> 16;
    bank--;
    object->slot.length = object->banks[bank]->clips[key & 0xFFFF].length - 1;
    update_motion_parameter_sets(object, index);
}

void apply_motion_track_sample_to_object(Track *track, f32 weight)
{
    Object *object = track->object;
    s32 clip = track->clip;
    s32 group = track->group;
    if (clip != track->last_clip || group != track->last_group)
        select_clip(object, 0, (clip + group * 6) | ((track->bank + 1) << 16));
    apply_motion_object_blend(object, 0.0f, weight);
}
