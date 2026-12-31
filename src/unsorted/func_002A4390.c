#include "m2c_prelude.h"

// 3.0.1b95|-O3,p|func_002A4390
#include "m2c_prelude.h"

typedef struct Joint {
    u8 unknown_00[0x30];
    s32 cached[3];
    u8 unknown_3C[4];
} Joint;

typedef struct Track {
    s32 key;
    u8 unknown_04[4];
    f32 time;
    f32 limit;
    Joint *joints;
} Track;

typedef struct PartHeader {
    u8 unknown_00[0x20];
    s32 count;
} PartHeader;

typedef struct Part {
    s32 state;
    s32 unknown_04;
} Part;

typedef struct PartList {
    PartHeader *header;
    s32 unknown_04;
    Part parts[1];
} PartList;

typedef struct Model {
    PartList *list;
    u8 unknown_004[0x410];
    u32 flags;
    s32 joint_count;
    Track track;
} Model;

typedef struct Pose {
    u8 unknown_000[0x1AE];
    s8 states[3];
    u8 unknown_1B1[3];
    f32 rate;
    u8 unknown_1B8[0x98];
} Pose;

typedef struct Info {
    u8 unknown_00[0x14];
    s16 first_part;
    s16 second_part;
    u8 unknown_18[0xE];
    s16 third_part;
} Info;

typedef struct Character {
    Info *info;
} Character;

typedef struct Object {
    Character *character;
    u8 unknown_004[0xC];
    Pose pose;
    Model *model;
    void *clip;
    s32 numbers[2];
    f32 times[2];
    s32 lengths[2];
    f32 blend;
    f32 blend_step;
    u8 unknown_288[8];
    void *list;
    u8 unknown_294[0x26];
    s8 is_looping;
    s8 extra_part;
} Object;

extern void update_character_animation_event_records(Pose *, f32);
extern void update_motion_parameter_sets(Model *, s32);
extern void apply_motion_object_blend(Model *, f32, f32);
extern s8 D_00428074;

static inline f32 get_rate(void)
{
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

static inline f32 limit(f32 value)
{
    return value > 1.0f ? 1.0f : (value < 0.0f ? 0.0f : value);
}

static inline void advance_time(s32 index, f32 step, Object *object)
{
    s32 length;

    object->times[index] += step;
    length = object->lengths[index];
    if (object->times[index] >= length - 1) {
        if (object->is_looping)
            object->times[index] -= length - 1;
        else
            object->times[index] = length - 1;
    }
}

static inline void select_motion(Model *model, s32 key)
{
    Track *track = &model->track;
    s32 i;

    if (track->key != key) {
        for (i = 0; i < model->joint_count; i++) {
            track->joints[i].cached[0] = -1;
            track->joints[i].cached[1] = -1;
            track->joints[i].cached[2] = -1;
        }
        track->limit = -1.0f;
    }
    track->key = key;
}

static inline void set_flags(u64 set, u64 clear, Model *model)
{
    model->flags &= ~0xC;
    model->flags &= ~clear;
    model->flags |= set;
}

/* Moves a character's motion on by one step and applies it to the model. */
void func_002A4390(Object *object, f32 step)
{
    Info *info;
    Pose *pose;
    Model *model;

    if (!object)
        return;
    model = object->model;
    if (model == 0)
        return;
    if (object->list) {
        s32 count;
        s32 i;
        void *clip = object->clip;

        info = object->character->info;
        pose = &object->pose;
        step *= pose->rate * get_rate();
        count = object->numbers[1] ? 2 : 1;
        for (i = 0; i < count; i++)
            advance_time(i, step, object);
        object->blend += object->blend_step * step;
        object->blend = limit(object->blend);
        if (clip) {
            s32 third;
            s32 first;
            s32 second;
            s32 part_count;

            update_character_animation_event_records(pose, object->times[0]);
            third = pose->states[2];
            first = pose->states[0];
            part_count = model->list->header->count;
            second = pose->states[1];
            if (third >= part_count)
                third = 0;
            if (first >= part_count)
                first = 0;
            if (second >= part_count)
                second = 0;
            if (info->third_part >= 0)
                model->list->parts[info->third_part].state = third;
            if (info->first_part >= 0)
                model->list->parts[info->first_part].state = first;
            if (info->second_part >= 0)
                model->list->parts[info->second_part].state = second;
            if (object->extra_part > 0)
                model->list->parts[object->extra_part].state = -(second == 0x16);
        }
    } else {
        advance_time(0, get_rate(), object);
    }
    set_flags(4, 0, model);
    select_motion(model, object->numbers[0]);
    model->track.time = object->times[0];
    update_motion_parameter_sets(model, 0);
    if (object->numbers[1]) {
        select_motion(model, object->numbers[1]);
        model->track.time = object->times[1];
        update_motion_parameter_sets(model, 1);
    }
    apply_motion_object_blend(model, 0.0f, object->blend);
}
