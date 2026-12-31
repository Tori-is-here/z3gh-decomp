#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct MotionQuaternion {
    f32 x, y, z, w;
} MotionQuaternion;

typedef struct MotionVector4 {
    f32 x, y, z, w;
} MotionVector4;

typedef union {
    u128 aligned;
    f32 value[4];
    MotionQuaternion quaternion;
} RigVector;

typedef union {
    RigVector column[4];
    f32 flat[16];
    f32 row[4][4];
} RigMatrix;

typedef struct {
    RigMatrix orientation;
    RigVector rotation;
} RigState;

typedef struct {
    u8 pad00[0x10];
    RigVector translation;
    u8 pad20[0x28];
    s16 matrix_index;
} RigResource;
typedef struct RigNode RigNode;

struct RigNode {
    RigMatrix world;
    u8 pad40[0x50];
    RigVector limits_origin;
    RigVector blend_from;
    u8 padB0[0x10];
    RigVector rotation;
    u8 padD0[0x54];
    RigNode *next;
    RigResource *resource;
};

typedef struct {
    u8 pad00[0x18];
    u32 flags;
    u8 pad1C[0x14];
    RigVector limits_upper;
    RigVector limits_lower;
    u8 pad50[0x14];
    f32 weight;
    u8 pad68[0x108];
    RigVector alternate_translation;
} RigSettings;

typedef struct {
    u8 pad00[8];
    RigState *state[256];
    RigMatrix *matrix;
} RigMotion;

typedef struct {
    RigMotion *motion;
} RigDriver;

typedef struct {
    RigVector current, desired;
} RigPositions;

extern RigDriver *D_00428184;
extern RigSettings *D_00428188;
extern RigNode *D_0042818C;
extern RigMatrix *D_004279A0;
extern RigPositions *D_004281A8;
extern MotionQuaternion D_00403000;
extern RigMatrix g_mode_vu_render_state_context_003A7000[];

extern void save_vu_matrix_and_load_optional();
extern void func_0013BD60(f32 *);
extern void motion_matrix_to_quaternion(MotionQuaternion *, f32 *);
extern void multiply_quaternion_xyzw(f32 *, f32 *, f32 *);
extern void motion_quaternion_to_euler_angles(f32 *, f32 *, f32 *, MotionQuaternion *);
extern void lerp_motion_quaternion_shortest_arc(f32, MotionQuaternion *, MotionQuaternion *,
                                                MotionQuaternion *);
extern void normalize_motion_quaternion(MotionQuaternion *, MotionQuaternion *);
extern void write_motion_matrix_from_quaternion(f32 *, MotionQuaternion *, MotionVector4 *);
extern void select_character_transform_matrix_with_vu_save(void *, s32, f32 *);
extern void transform_vectors_with_vu_matrix(f32[4][4]);

static inline f32 clamp_to_unit(f32 value)
{
    if (value > 1.0f)
        return 1.0f;
    if (value < 0.0f)
        return 0.0f;
    return value;
}

static inline void minimum(void *out, void *in, void *bound)
{
    asm volatile {
        lqc2 vf1, 0(in)
        lqc2 vf2, 0(bound)
        vmini.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void maximum(void *out, void *in, void *bound)
{
    asm volatile {
        lqc2 vf1, 0(in)
        lqc2 vf2, 0(bound)
        vmax.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void translate(void *input)
{
    asm volatile {
        lqc2 vf1, 0(input)
        vmulax.xyzw ACC, vf28, vf1
        vmadday.xyzw ACC, vf29, vf1
        vmaddaz.xyzw ACC, vf30, vf1
        vmaddw.xyzw vf31, vf31, vf0
    }
}

void func_001D3F40(void *angles_in, void *rotation_in)
{
    f32 weight;
    RigSettings *settings;
    RigVector *origin;
    RigNode *node;
    RigMotion *motion;
    RigState *state;
    RigVector rotation;
    MotionQuaternion angles;
    RigDriver *driver;
    RigResource *resource;
    RigVector limit;

    driver = D_00428184;
    angles = D_00403000;
    settings = D_00428188;
    node = D_0042818C;
    resource = node->resource;
    motion = driver->motion;
    state = motion->state[resource->matrix_index];
    if (angles_in != 0) {
        save_vu_matrix_and_load_optional(node, rotation_in);
        func_0013BD60(angles_in);
        motion_matrix_to_quaternion(&rotation.quaternion, 0);
        vu_restore_transform();
    } else {
        multiply_quaternion_xyzw(rotation.value, node->rotation.value, rotation_in);
    }
    motion_quaternion_to_euler_angles(&angles.x, &angles.y, &angles.z, &rotation.quaternion);
    origin = &node->limits_origin;
    if (!(settings->flags & 0x20)) {
        vu_add(&limit, origin, &settings->limits_upper);
        minimum(&angles, &angles, &limit);
        vu_subtract(&limit, origin, &settings->limits_lower);
        maximum(&angles, &angles, &limit);
    }
    if (settings->flags & 1)
        angles.x = origin->value[0];
    if (settings->flags & 2)
        angles.y = origin->value[1];
    if (settings->flags & 4)
        angles.z = origin->value[2];
    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
    weight = settings->weight;
    func_0013BD60(&angles.x);
    motion_matrix_to_quaternion(&rotation.quaternion, 0);
    weight = clamp_to_unit(weight);
    if (!(weight <= 0.0f)) {
        lerp_motion_quaternion_shortest_arc(weight, &rotation.quaternion, &rotation.quaternion,
                                            &node->blend_from.quaternion);
        normalize_motion_quaternion(&rotation.quaternion, &rotation.quaternion);
        write_motion_matrix_from_quaternion(0, &rotation.quaternion, 0);
    }
    vu_copy(&node->rotation, &rotation);
    vu_copy(&state->rotation, &rotation);
    vu_store_transform(&state->orientation);
    vu_store_transform(node);
    vu_restore_transform();
    select_character_transform_matrix_with_vu_save(motion, resource->matrix_index,
                                                   motion->matrix[resource->matrix_index].flat);
    save_vu_matrix_and_load_optional(0);
    transform_vectors_with_vu_matrix(motion->matrix[resource->matrix_index].row);
    vu_store_transform(D_004279A0);
    if (settings->flags & 0x10) {
        translate(&settings->alternate_translation);
    } else {
        translate(&node->next->resource->translation);
    }
    vu_store_position(&D_004281A8->desired);
    vu_restore_transform();
}
