#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct {
    Vector axes[3];
    Vector position;
} Matrix;

typedef struct {
    u8 unknown_000[0x408];
    Matrix *matrices;
} Motion;

typedef struct {
    s16 unknown_00[2];
    s16 body;
    u8 unknown_06[0xE];
    s16 hands[2];
    s16 arms[2];
    s16 legs[2];
} Bones;

typedef struct {
    f32 unknown_00;
    f32 hand_height;
    f32 arm_height;
} Sizes;

typedef struct {
    u8 unknown_0000[0x44];
    f32 base;
    u8 unknown_0048[0x608];
    Vector points[32];
    u8 unknown_0850[0x338];
    Motion *motion;
    Bones *bones;
    u8 unknown_0B90[0x24];
    Sizes *sizes;
    u8 unknown_0BB8[0xE4];
    f32 speed;
    u8 unknown_0CA0[0xBA8];
    f32 height;
    u8 unknown_184C[0x19C];
    s16 is_active[5];
    f32 weights[5];
    f32 offset;
    u8 unknown_1A0C[0x5ED];
    s8 is_frozen;
} Actor;

typedef struct {
    u8 unknown_0000[0x8930];
    f32 time_step;
} RenderData;

typedef struct {
    Actor *actor;
    s32 kind;
    s16 unknown_08;
    f32 unknown_0C;
} Query;

extern RenderData *g_render_data_base;
extern void apply_masked_motion_matrix_offsets(Vector *, s32);
extern void apply_motion_chain_point_rotation(Motion *, s32, Vector *);
extern f32 query_collision_height(f32, f32, Query *);
extern void func_001D6200(Motion *, s32, Vector *, s32);

static inline void get_bone_position(Vector *position, Motion *motion, s32 bone)
{
    vu_copy(position, &motion->matrices[bone].position);
}

static inline void update_weight(f32 step, s32 index, Actor *actor)
{
    if (actor->is_active[index])
        actor->weights[index] += step;
    else
        actor->weights[index] -= step;
    actor->weights[index] = (actor->weights[index] > 1.0f)
                                ? 1.0f
                                : ((actor->weights[index] < 0.0f) ? 0.0f : (actor->weights[index]));
}

static inline f32 get_offset(Actor *actor)
{
    return actor->offset;
}

static inline f32 get_height(f32 size, f32 height, Actor *actor)
{
    height += size;
    height -= actor->base;
    height += actor->offset;
    return height;
}

static inline Sizes *get_sizes(Actor *actor)
{
    return actor->sizes;
}

/* Keeps the body, the hands and the feet of a fighter from going below the ground. */
void func_001DD0D0(Actor *actor)
{
    Vector point;
    Vector position;
    Query query;
    f32 step;
    f32 height;
    f32 limb_height;
    step = actor->speed * g_render_data_base->time_step;
    if (step > 0.0f) {
        f32 change = 0.35f * step;
        update_weight(change, 0, actor);
        update_weight(change, 1, actor);
        update_weight(change, 2, actor);
        update_weight(change, 3, actor);
        update_weight(change, 4, actor);
    }
    apply_masked_motion_matrix_offsets(actor->points, 0xF004);
    query.actor = actor;
    query.unknown_08 = -1;
    get_bone_position(&position, actor->motion, actor->bones->body);
    vu_copy(&point, &actor->points[2]);
    if (get_height(1.5f, actor->height, actor) > position.y) {
        query.kind = 2;
        height = query_collision_height(point.x, point.z, &query);
        height = get_height(1.5f, height, actor);
        if (height > position.y) {
            position.y = height;
            apply_motion_chain_point_rotation(actor->motion, actor->bones->body, &position);
        }
    }
    get_bone_position(&position, actor->motion, actor->bones->arms[0]);
    vu_copy(&point, &actor->points[12]);
    query.kind = 12;
    height = query_collision_height(point.x, point.z, &query);
    height = get_height(actor->sizes->arm_height, height, actor);
    if (height > (0.1f + position.y)) {
        position.y = height;
        func_001D6200(actor->motion, actor->bones->arms[0], &position, 0);
    } else if (((!actor->is_frozen) && (actor->weights[0] > 0.0f)) && (height < (position.y - 0.1f))) {
        position.y -= actor->weights[0] * (position.y - height);
        func_001D6200(actor->motion, actor->bones->arms[0], &position, 0);
    }
    get_bone_position(&position, actor->motion, actor->bones->arms[1]);
    vu_copy(&point, &actor->points[13]);
    query.kind = 13;
    limb_height = query_collision_height(point.x, point.z, &query);
    limb_height = get_height(actor->sizes->arm_height, limb_height, actor);
    if (limb_height > (0.1f + position.y)) {
        position.y = limb_height;
        func_001D6200(actor->motion, actor->bones->arms[1], &position, 0);
    } else if (((!actor->is_frozen) && (actor->weights[1] > 0.0f)) && (limb_height < (position.y - 0.1f))) {
        position.y -= actor->weights[1] * (position.y - limb_height);
        func_001D6200(actor->motion, actor->bones->arms[1], &position, 0);
    }
    get_bone_position(&position, actor->motion, actor->bones->legs[0]);
    vu_copy(&point, &actor->points[14]);
    if (get_height(actor->sizes->hand_height, actor->height, actor) > position.y) {
        query.kind = 14;
        limb_height = query_collision_height(point.x, point.z, &query);
        limb_height = get_height(actor->sizes->hand_height, limb_height, actor);
        if (limb_height > position.y) {
            position.y = limb_height;
            func_001D6200(actor->motion, actor->bones->hands[0], &position, 1);
        }
    }
    get_bone_position(&position, actor->motion, actor->bones->legs[1]);
    vu_copy(&point, &actor->points[15]);
    if (get_height(actor->sizes->hand_height, actor->height, actor) > position.y) {
        query.kind = 15;
        limb_height = query_collision_height(point.x, point.z, &query);
        limb_height = get_height(actor->sizes->hand_height, limb_height, actor);
        if (limb_height > position.y) {
            position.y = limb_height;
            func_001D6200(actor->motion, actor->bones->hands[1], &position, 1);
        }
    }
}
