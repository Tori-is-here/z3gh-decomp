#include "m2c_prelude.h"
typedef struct Joint { u8 unknown_00[0x30]; } Joint;
typedef struct Pose {
    Joint joints[8];
    Joint *pointers[8];
    s32 unknown_1A0;
    void *clips;
    u8 flags[6];
    u8 states[3];
    u8 unknown_1B1[3];
    f32 weight;
    f32 time;
    f32 last;
    s32 unknown_1C0;
    s16 unknown_1C4;
    u8 unknown_1C6[0x7E];
    s32 unknown_244;
    u8 unknown_248[8];
} Pose;
typedef struct Entry { u8 unknown_00[8]; void *data; u8 unknown_0C[4]; } Entry;
typedef struct Table { u8 unknown_00[0x14]; Entry *entries; } Table;
typedef struct Model { u8 unknown_000[0x46C]; Table *tables[1]; } Model;
typedef struct Clip { s16 number; u8 unknown_02[0x1A]; s32 second; } Clip;
typedef struct ClipList { u8 unknown_00[0x14]; Clip **clips; } ClipList;
typedef struct Object {
    u8 unknown_000[0x10];
    Pose pose;
    Model *model;
    Clip *clip;
    s32 first_number;
    s32 second_number;
    f32 first_time;
    f32 second_time;
    void *first_data;
    void *second_data;
    f32 speed;
    f32 blend;
    u8 unknown_288[8];
    ClipList *list;
    u8 unknown_294[0x26];
    s8 mode;
} Object;
extern void *memset(void *, s32, u32);
extern void func_002A4390(Object *, f32);
static inline void reset_pose(Pose *pose)
{
    s32 i;

    pose->last = -1.0f;
    pose->weight = 1.0f;
    pose->unknown_1C4 = 0;
    pose->time = 0.0f;
    pose->states[0] = 0;
    pose->states[1] = 0;
    pose->states[2] = 0;
    pose->flags[0] = 0;
    pose->unknown_1A0 = 0;
    for (i = 0; i < 8; i++)
        pose->pointers[i] = &pose->joints[i];
    pose->flags[1] = 0;
    pose->flags[2] = 0;
    pose->flags[3] = 0;
    pose->flags[4] = 0;
    pose->flags[5] = 0;
    pose->unknown_244 = 0;
}
static inline void *find_data(Model *model, s32 number)
{
    s32 table = (number >> 16) - 1;
    s32 entry = number & 0xFFFF;

    return model->tables[table]->entries[entry].data;
}
static inline f32 limit(f32 value)
{
    return value > 1.0f ? 1.0f : (value < 0.0f ? 0.0f : value);
}
void func_002A47A0(Object *object, f32 speed, s32 number, f32 blend, s32 mode)
{
    ClipList *list;
    Clip *clip;
    Pose *pose;

    if (object == 0)
        return;
    if (object->model == 0)
        return;
    list = object->list;
    if (list != 0) {
        pose = &object->pose;
        clip = list->clips[number];
        reset_pose(pose);
        memset(pose, 0, sizeof(Pose));
        reset_pose(pose);
        pose->clips = list;
        pose->unknown_1C0 = 0;
        object->clip = clip;
        object->first_number = clip->number | 0xC0000;
        object->first_time = 0.0f;
        object->first_data = find_data(object->model, object->first_number);
        object->second_number = 0;
        if (clip->second >= 0) {
            object->second_number = clip->second | 0xD0000;
            object->second_time = 0.0f;
            object->second_data = find_data(object->model, object->second_number);
        }
    } else {
        object->speed = 1.0f;
        object->blend = 0.0f;
        object->first_number = 0xC0000;
        object->first_time = 0.0f;
        object->first_data = find_data(object->model, object->first_number);
    }
    object->speed = limit(speed);
    object->blend = limit(blend);
    object->mode = mode;
    func_002A4390(object, 0.0f);
}
