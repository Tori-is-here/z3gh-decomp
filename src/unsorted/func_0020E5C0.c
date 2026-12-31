#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct Matrix {
    f32 values[4][4];
} Matrix;

typedef struct Motion {
    s32 unknown_000;
    void *factory;
    u8 unknown_008[0x400];
    Matrix *matrices;
} Motion;

typedef struct Actor {
    u8 unknown_0000[0x650];
    Vector joints[22];
    Vector previous_joints[22];
    u8 unknown_0910[0x278];
    Motion *motion;
    u8 unknown_0B8C[0x7C8];
    struct Actor *opponent;
    u8 unknown_1358[0x44C];
    s32 angle;
} Actor;

typedef struct Effect {
    u8 unknown_0000[0x20];
    Vector direction;
    u8 unknown_0030[0x10];
    Vector rotation;
    u8 unknown_0050[0x6];
    s16 kind;
    u8 unknown_0058[0x14];
    Actor *actor;
    u8 unknown_0070[0x4];
    s32 flags;
    s32 joint;
    s32 other_joint;
    u8 unknown_0080[0xC];
    s32 axes;
    u8 unknown_0090[0x1E];
    s16 unknown_AE;
} Effect;

typedef struct Look {
    Vector position, target;
} Look;

extern u8 *g_render_data_base;
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(Vector *, const Vector *, const Vector *);
extern void func_0020F100(s16, char *);
extern s32 find_motion_factory_entry(void *, char *);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_about_y(s32);
extern void motion_matrix_to_quaternion(Vector *, void *);

static inline void turn_effect(Effect *effect, Vector *axis, Vector *direction, s32 axes)
{
    build_half_angle_quaternion(&effect->rotation, axis, direction);
    vu_copy(&effect->direction, direction);
    effect->axes = axes;
    effect->flags |= 0x10;
}

void func_0020E5C0(Effect *effect)
{
    Look **look = (Look **)(g_render_data_base + 0x264);
    Actor *actor;
    char name[8];
    Vector up = {0.0f, 1.0f, 0.0f, 1.0f};
    Vector forward = {0.0f, 0.0f, 1.0f, 1.0f};
    Vector direction;
    s32 joint;

    switch (effect->kind) {
    case 0:
        break;
    case 1:
        effect->flags |= 0x10;
        break;
    case 2:
        actor = effect->actor;
        vu_subtract(&direction, &actor->opponent->joints[0], &actor->joints[0]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &up, &direction, 2);
        break;
    case 5:
        actor = effect->actor;
        vu_subtract(&direction, &actor->opponent->joints[0], &actor->joints[0]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &forward, &direction, 4);
        break;
    case 3:
        actor = effect->actor;
        vu_subtract(&direction, &actor->joints[0], &actor->opponent->joints[0]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &up, &direction, 2);
        break;
    case 6:
        actor = effect->actor;
        vu_subtract(&direction, &actor->joints[0], &actor->opponent->joints[0]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &forward, &direction, 4);
        break;
    case 4: {
        Vector offset;

        vu_subtract(&offset, &(*look)->target, &(*look)->position);
        vu_copy(&direction, &offset);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &up, &direction, 2);
        break;
    }
    case 7: {
        Vector offset;

        vu_subtract(&offset, &(*look)->target, &(*look)->position);
        vu_copy(&direction, &offset);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &forward, &direction, 4);
        break;
    }
    case 8:
        func_0020F100(effect->other_joint, name);
        joint = find_motion_factory_entry(effect->actor->motion->factory, name);
        push_vu_register_state(NULL);
        {
            Matrix *matrix = &effect->actor->motion->matrices[joint];
            vu_load_transform(matrix);
        }
        rotate_loaded_vu_matrix_about_y(effect->actor->angle);
        motion_matrix_to_quaternion(&effect->rotation, NULL);
        pop_vu_register_states(1);
        effect->flags |= 0x10;
        break;
    case 9:
        effect->flags |= 0x10;
        break;
    case 10:
        vu_subtract(&direction, &effect->actor->joints[effect->joint],
                    &effect->actor->previous_joints[effect->joint]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &up, &direction, 2);
        break;
    case 11:
        vu_subtract(&direction, &effect->actor->previous_joints[effect->joint],
                    &effect->actor->joints[effect->joint]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &up, &direction, 2);
        break;
    case 12:
        vu_subtract(&direction, &effect->actor->joints[effect->other_joint],
                    &effect->actor->joints[effect->joint]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &up, &direction, 2);
        break;
    case 13:
        vu_subtract(&direction, &effect->actor->joints[effect->joint],
                    &effect->actor->previous_joints[effect->joint]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &forward, &direction, 4);
        break;
    case 14:
        vu_subtract(&direction, &effect->actor->previous_joints[effect->joint],
                    &effect->actor->joints[effect->joint]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &forward, &direction, 4);
        break;
    case 15:
        vu_subtract(&direction, &effect->actor->joints[effect->other_joint],
                    &effect->actor->joints[effect->joint]);
        normalize_vector3_in_place(&direction);
        turn_effect(effect, &forward, &direction, 4);
        break;
    case 16:
        effect->flags |= 0x80;
        break;
    case 17:
        effect->flags |= 0x80;
        effect->unknown_AE = 1;
        break;
    }
}
