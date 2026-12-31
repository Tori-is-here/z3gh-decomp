#include "m2c_prelude.h"

typedef struct Joint {
    u8 unknown_00[0x30];
    s32 cached[3];
    u8 unknown_3C[4];
} Joint;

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
} Object;

typedef struct Motion {
    Object *object;
    f32 length;
    s32 bank;
    u8 unknown_0C[4];
    s32 clip;
    u8 unknown_14[4];
    s32 active;
    f32 rate;
} Motion;

typedef struct Matrix {
    u8 unknown_00[0x50];
} Matrix;

typedef struct Table {
    u8 unknown_00[0x14];
    Matrix *matrices;
} Table;

typedef struct Resource {
    u8 unknown_00[0x1C];
    Table **tables;
} Resource;

typedef struct Model {
    Resource *resource;
} Model;

typedef struct Owner {
    s32 unknown_00;
    Model *model;
    Motion *motion;
} Owner;

typedef struct Work {
    s32 unknown_00;
    void *header;
    void *node;
    s32 joint;
    u8 position[0x40];
    f32 scale;
    u8 unknown_54[0x2C];
} Work;

typedef struct Record {
    u8 unknown_00[0x20];
    s32 flags;
    u8 unknown_24[0xC];
    Work work;
} Record;

extern u8 *D_004D27CC[];
extern char D_00420DC8[];
extern void *get_resource_header_entry(u8 *, s32);
extern void *create_ordered_resource_record_with_children(void *, s32, s32);
extern Record *register_priority_ordered_record(s32, char *, Owner *, void (*)(Record *), void (*)(Record *));
extern void func_001F44F0(Record *);
extern void func_001F45A0(Record *);
extern void *memset(void *, s32, u32);
extern void apply_render_parameter_pair_if_second_nonzero(Object *, f32, f32);
extern void select_character_transform_matrix_with_vu_save(Object *, s32, void *);
extern void func_002A3AF0(void *, void *);

static inline void start_motion(Motion *motion)
{
    Object *object;
    Slot *slot;
    s32 key;
    s32 i;

    if (motion != 0) {
        motion->active = 1;
        key = ((motion->bank + 1) << 16) | motion->clip;
        object = motion->object;
        slot = &object->slot;
        if (slot->key != key) {
            for (i = 0; i < object->joint_count; i++) {
                slot->joints[i].cached[0] = -1;
                slot->joints[i].cached[1] = -1;
                slot->joints[i].cached[2] = -1;
            }
            slot->time = -1.0f;
        }
        slot->key = key;
        motion->object->slot.length = motion->length;
        apply_render_parameter_pair_if_second_nonzero(motion->object, 0.0f, motion->rate);
    }
}

void func_001F6DC0(Owner *owner, s32 joint, s32 id, f32 scale)
{
    u8 *resource = D_004D27CC[0];
    void *header = get_resource_header_entry(resource, 0x280);
    void *model = get_resource_header_entry(resource, id);
    void *node;
    Record *record;
    Work *work;

    if (model != 0) {
        node = create_ordered_resource_record_with_children(model, 0x2000000, 0);
        record =
            register_priority_ordered_record(0x85000000, D_00420DC8, owner, func_001F44F0, func_001F45A0);
        record->flags &= ~0x800;
        record->flags |= 0x800;
        memset(&record->work, 0, 0x80);
        record->work.header = header;
        record->work.node = node;
        record->work.joint = joint;
        record->work.scale = scale;
        work = &record->work;
        if (owner->motion != 0) {
            start_motion(owner->motion);
            select_character_transform_matrix_with_vu_save(owner->motion->object, joint, work->position);
        } else {
            func_002A3AF0(&owner->model->resource->tables[0]->matrices[joint], work->position);
        }
    }
}
