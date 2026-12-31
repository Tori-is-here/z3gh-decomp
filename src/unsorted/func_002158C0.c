#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Range {
    f32 first, second;
} Range;

typedef struct Point {
    s32 kind;
    s32 unknown_04;
} Point;

typedef struct Frame {
    s32 unknown_00, unknown_04, length, unknown_0C;
} Frame;

typedef struct Clips {
    u8 unknown_00[0x14];
    Frame *frames;
} Clips;

typedef struct Motion {
    u8 unknown_000[0x46C];
    Clips *banks[1];
} Motion;

typedef struct PointList {
    s32 unknown_00;
    s32 count;
    Point points[1];
} PointList;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
} Actor;

typedef struct Setup {
    u8 unknown_00[0x88];
    f32 values[4];
    Range range;
} Setup;

typedef struct Request {
    Vector position;
    Vector axis;
    Vector angle;
    u8 unknown_30[0x20];
    s16 kind;
    s16 unknown_52;
    s16 mode;
    u8 unknown_56[4];
    s16 unknown_5A, unknown_5C, point_kind;
    Setup *setup;
    s32 unknown_64;
    s32 unknown_68;
    Actor *actor;
    s32 unknown_70;
    s32 flags;
    s32 unknown_78;
    s32 unknown_7C;
    f32 unknown_80;
    f32 time;
    s32 unknown_88;
    s32 rotation_flags;
    s16 slot;
    s16 unknown_92;
    s16 model, unknown_96, points, motion;
    s32 unknown_9C;
    s16 model_index, unknown_A2, point_index, motion_index;
    s32 unknown_A8;
    s16 clip, unknown_AE;
} Request;

typedef struct Body {
    u8 unknown_00[0x2C];
    s32 flags;
    u8 unknown_30[0xC];
    s32 unknown_3C;
    s32 unknown_40;
    s16 unknown_44, slot, unknown_48, unknown_4A;
    s16 unknown_4C;
    s16 unknown_4E;
} Body;

typedef struct Task {
    u8 unknown_00[8];
    void (*update)();
    void (*release)();
    u8 unknown_10[8];
    f32 time;
    s32 unknown_1C;
    Body body;
} Task;

typedef struct Slot {
    u8 unknown_0000[0x10];
    Vector position;
    u8 unknown_0020[0x20];
    f32 matrix[4][4];
    u8 unknown_0080[8];
    u8 *model;
    u8 *motion_data;
    u8 unknown_0090[4];
    PointList *points;
    u8 unknown_0098[4];
    Motion *motion;
    u8 unknown_00A0[0x2044];
    s32 texture;
    u8 unknown_20E8[8];
    f32 time, previous_time, length, speed;
    s32 clip;
    u8 unknown_2104[0x14];
    Range range;
    u8 unknown_2120[8];
    f32 values[4];
    u8 unknown_2138[8];
} Slot;

typedef struct Part {
    u8 unknown_00[0x50];
    f32 matrix[4][4];
    u8 unknown_90[0x30];
} Part;

extern u8 D_0051E750[];
extern Part D_0053FB50[];
extern void build_half_angle_quaternion(void *, void *, void *);
extern s32 func_0020D360(s32, s32, s32);
extern PointList *func_0020D490(s32, s32, s32);
extern u8 *func_0020D630(s32, s32, s32);
extern void func_00211BC0(s32);
extern void func_002139F0();
extern void func_00213BE0();
extern void func_00213D50();
extern void func_00214A20();
extern Task *func_00217720(s16, s16);
extern Motion *create_motion_object(void *, u32, s32);
extern void *memset(void *, s32, u32);
extern void populate_object_resource_match_indices(void *, s32, void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void write_motion_matrix_from_quaternion(void *, const void *, const void *);

static inline void set_rotation(s32 number, Vector *direction, s32 kind, s32 flags)
{
    switch (kind) {
    case 0: {
        f32(*matrix)[4] = ((Slot *)D_0051E750)[number].matrix;
        Vector forward = {0.0f, 0.0f, 1.0f, 1.0f};
        Vector up = {0.0f, 1.0f, 0.0f, 1.0f};
        Vector rotation;
        Vector position;

        if (flags & 2)
            build_half_angle_quaternion(&rotation, &up, direction);
        if (flags & 4)
            build_half_angle_quaternion(&rotation, &forward, direction);
        save_vu_matrix_and_load_optional(matrix);
        vu_store_position(&position);
        vu_restore_transform();
        write_motion_matrix_from_quaternion(matrix, &rotation, &position);
        break;
    }
    case 1: {
        Part *part = &D_0053FB50[number];
        Vector forward = {0.0f, 0.0f, 1.0f, 1.0f};
        Vector up = {0.0f, 1.0f, 0.0f, 1.0f};
        Vector rotation;
        Vector position;

        if (flags & 2)
            build_half_angle_quaternion(&rotation, &up, direction);
        if (flags & 4)
            build_half_angle_quaternion(&rotation, &forward, direction);
        save_vu_matrix_and_load_optional(part->matrix);
        vu_store_position(&position);
        vu_restore_transform();
        write_motion_matrix_from_quaternion(part->matrix, &rotation, &position);
        break;
    }
    }
}

static inline s32 get_length(Motion *motion, s32 clip)
{
    s32 frame = clip & 0xFFFF;
    s32 bank = (clip >> 16) - 1;

    return motion->banks[bank]->frames[frame].length;
}

static inline void set_clip(Slot *slot, s32 clip)
{
    f32 speed;

    slot->clip = clip | 0x10000;
    slot->speed = 1.0f;
    speed = 1.0f;
    slot->time = -speed;
    slot->previous_time = -speed;
    slot->length = get_length(slot->motion, slot->clip);
}

static inline void load_motion(Request *request)
{
    Slot *slot = &((Slot *)D_0051E750)[request->slot];

    slot->motion_data = func_0020D630(request->actor->side, request->motion, request->motion_index);
    slot->motion = create_motion_object(slot->points, 0, 0);
    populate_object_resource_match_indices(slot->motion, 0, slot->motion_data);
    set_clip(slot, request->clip);
}

static inline void set_point_kinds(Slot *slot, Request *request)
{
    s32 i;
    s32 count = slot->points->count;

    for (i = 0; i < count; i++)
        slot->points->points[i].kind = request->point_kind;
}

static inline void set_range(s32 slot, f32 first, f32 second)
{
    ((Slot *)D_0051E750)[slot].range.first = first;
    ((Slot *)D_0051E750)[slot].range.second = second;
}

void func_002158C0(Request *request)
{
    s32 side = request->actor->side;
    Task *task;
    Body *body;
    Slot *slot;
    f32(*matrix)[4];

    if (request->time <= 0.0f)
        return;
    if (!(request->flags & 0x80) && (u32)(request->mode - 11) < 2) {
        task = func_00217720(side, request->kind);
        if (task == NULL)
            return;
        task->update = func_002139F0;
        task->release = NULL;
        if (request->time)
            task->time = request->time;
        else
            task->time = 100.0f;
        body = &task->body;
        memset(body, 0, sizeof(Body));
        slot = &((Slot *)D_0051E750)[request->slot];
        func_00211BC0(request->slot);
        vu_copy(&slot->position, &request->position);
        body->flags = request->flags;
        body->unknown_3C = request->unknown_78;
        body->slot = request->slot;
        body->unknown_48 = request->unknown_5A;
        body->unknown_4A = request->unknown_5C;
    }
    task = func_00217720(side, request->kind);
    if (task == NULL)
        return;
    task->update = func_00213D50;
    task->release = func_00214A20;
    task->time = request->time;
    body = &task->body;
    memset(body, 0, sizeof(Body));
    body->slot = request->slot;
    body->unknown_48 = request->unknown_5A;
    body->unknown_4A = request->unknown_5C;
    body->flags = request->flags;
    body->unknown_3C = request->unknown_78;
    body->unknown_4C = request->unknown_AE;
    task = func_00217720(side, 0x40);
    if (task == NULL)
        return;
    task->update = func_00213BE0;
    task->release = NULL;
    task->time = request->time;
    body = &task->body;
    memset(body, 0, sizeof(Body));
    body->slot = request->slot;
    body->unknown_48 = request->unknown_5A;
    body->unknown_4A = request->unknown_5C;
    body->unknown_44 = request->unknown_68;
    slot = &((Slot *)D_0051E750)[request->slot];
    side = request->actor->side;
    slot->model = func_0020D630(side, request->model, request->model_index);
    slot->texture = func_0020D360(side, request->model, request->model_index);
    if (request->point_index > 0) {
        slot->points = func_0020D490(side, request->points, request->point_index);
        set_point_kinds(slot, request);
    } else {
        slot->points = NULL;
    }
    load_motion(request);
    set_range(request->slot, request->setup->range.first, request->setup->range.second);
    ((Slot *)D_0051E750)[request->slot].values[0] = request->setup->values[0];
    ((Slot *)D_0051E750)[request->slot].values[1] = request->setup->values[1];
    ((Slot *)D_0051E750)[request->slot].values[2] = request->setup->values[2];
    ((Slot *)D_0051E750)[request->slot].values[3] = request->setup->values[3];
    matrix = ((Slot *)D_0051E750)[request->slot].matrix;
    save_vu_matrix_and_load_optional(matrix);
    vu_load_position(&request->position);
    vu_store_transform(matrix);
    vu_restore_transform();
    set_rotation(request->slot, &request->angle, 0, request->rotation_flags);
}
