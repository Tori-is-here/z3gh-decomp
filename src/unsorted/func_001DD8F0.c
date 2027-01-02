#include "m2c_prelude.h"
#include "vu_inline.h"
#include <math.h>

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;
typedef struct Bone {
    u8 unknown_00[0x10];
    Vector position;
    u8 unknown_20[0x30];
} Bone;
typedef struct Skeleton {
    u8 unknown_00[0x14];
    Bone *bones;
} Skeleton;
typedef struct Joint {
    f32 matrix[4][4];
    Vector rotation;
    Vector position;
} Joint;
typedef struct Channel {
    s32 unknown_00;
    s32 mode;
} Channel;
typedef struct Channels {
    u8 unknown_00[4];
    Channel channels[1];
} Channels;
typedef struct Pose {
    Channels *channels;
    Skeleton *skeleton;
    Joint *joints[256];
    f32 (*matrices)[4][4];
} Pose;
typedef struct JointMap {
    s16 unknown_00;
    s16 neck;
    s16 upper_body;
    s16 head;
    u8 unknown_08[0x1C];
    s16 parent;
    s16 eyes;
} JointMap;
typedef struct Character Character;
struct Character {
    u8 unknown_0000[0x660];
    Vector position;
    u8 unknown_0670[0x14];
    f32 height;
    u8 unknown_0688[0x500];
    Pose *pose;
    JointMap *joints;
    u8 unknown_0B90[0x10C];
    f32 speed;
    u8 unknown_0CA0[8];
    f32 weight;
    s16 state;
    u8 unknown_0CAE[0xA];
    f32 distance;
    u8 unknown_0CBC[0x698];
    Character *opponent;
    u8 unknown_1358[0x4C];
    s16 action;
    u8 unknown_13A6[0x50A];
    Vector target;
    f32 look_weight;
    f32 neck_turn;
    f32 body_pitch;
    f32 body_turn;
    f32 head_pitch;
    f32 head_turn;
    s32 is_look_reset;
    u8 unknown_18DC[0x723];
    s8 is_looking;
};
typedef struct Render {
    u8 unknown_0000[0x264];
    Vector *camera;
    u8 unknown_0268[0x86C8];
    f32 speed;
    s32 unknown_8934;
    s32 mode;
    u8 unknown_893C[0x48];
    s16 is_frozen;
} Render;
extern Render *g_render_data_base;
extern f32 atan2f(f32, f32);
extern void motion_quaternion_to_euler_angles(f32 *, f32 *, f32 *, void *);
extern void motion_float_angles_to_quaternion(void *, f32, f32, f32);
extern void lerp_motion_quaternion_shortest_arc(f32, void *, void *, void *);
extern void write_motion_matrix_from_quaternion(void *, void *, void *);
extern void save_vu_matrix_and_load_optional(void *);
extern void transform_vectors_with_vu_matrix(void *);
extern void apply_quaternion_transform_to_vu_matrix(void *, void *);
extern void invert_affine_matrix_or_current_vu_transform(void *);
static inline void transform_point(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(dst)
    }
}

static inline f32 get_rate(s32 is_reset, f32 weight, f32 step)
{
    return (is_reset) ? (1.0f) : ((weight * 0.1f) * step);
}

static inline f32 root(f32 value)
{
    f32 result;
    asm volatile { sqrt.s result, value }
    return result;
}

static inline f32 get_slope(f32 *direction)
{
    f32 sum = (direction[0] * direction[0]) + (direction[2] * direction[2]);
    f32 length = root(sum);
    if (length > 0.0f)
        return direction[1] / length;
    return direction[1];
}

void func_001DD8F0(Character *character)
{
    f32 step;
    f32 angles[4];
    Vector target;
    Vector rotation;
    f32 weight;
    Render *render = g_render_data_base;
    f32 matrix[4][4];
    f32 speed;
    f32 angle;
    f32 slope;
    Pose *pose;
    f32 direction[4];
    f32 rate;
    s32 is_reset;
    Joint *joint;
    pose = character->pose;
    step = render->speed * character->speed;
    joint = 0;
    is_reset = 0;
    speed = (character->weight > 0.1f) ? (character->weight) : (0.1f);
    if (character->is_look_reset) {
        character->look_weight = (character->is_looking) ? (1.0f) : (0.0f);
        character->is_look_reset = 0;
        is_reset = 1;
    } else {
        if (character->is_looking && ((render->mode != 4) || (!render->is_frozen)))
            character->look_weight = (speed * step) + character->look_weight;
        else
            character->look_weight -= speed * step;
        character->look_weight = (character->look_weight > 1.0f)
                                     ? (1.0f)
                                     : ((character->look_weight < 0.0f) ? (0.0f) : (character->look_weight));
    }
    if (character->look_weight == 0.0f) {
        motion_quaternion_to_euler_angles(&angles[0], &angles[1], &angles[2],
                                          &pose->joints[character->joints->neck]->rotation);
        character->neck_turn = angles[1];
        motion_quaternion_to_euler_angles(&angles[0], &angles[1], &angles[2],
                                          &pose->joints[character->joints->upper_body]->rotation);
        character->body_pitch = angles[0];
        character->body_turn = angles[1];
        motion_quaternion_to_euler_angles(&angles[0], &angles[1], &angles[2],
                                          &pose->joints[character->joints->head]->rotation);
        character->head_pitch = angles[0];
        character->head_turn = angles[1];
        return;
    }
    if (is_reset || (step > 0.0f)) {
        vu_copy(&target, &character->opponent->position);
        target.y = character->opponent->height;
        if ((((render->mode == 4) && (character->action > (-1))) && (!character->state)) &&
            (character->distance > 36000.0f)) {
            vu_copy(&target, render->camera);
            character->look_weight = 1.0f;
            pose->channels->channels[character->joints->eyes].mode = 6;
        }
        vu_copy(&character->target, &target);
    } else {
        vu_copy(&target, &character->target);
    }
    joint = pose->joints[character->joints->upper_body];
    motion_quaternion_to_euler_angles(&angles[0], &angles[1], &angles[2], &joint->rotation);
    save_vu_matrix_and_load_optional(character);
    transform_vectors_with_vu_matrix(pose->matrices[character->joints->parent]);
    vu_translate(&pose->skeleton->bones[character->joints->upper_body].position);
    vu_store_transform(matrix);
    invert_affine_matrix_or_current_vu_transform(0);
    transform_point(&target, direction);
    vu_restore_transform();
    weight = ((character->look_weight < 0.5f) ? (character->look_weight) : (0.5f)) * 2.0f;
    angle = atan2f(direction[0], direction[2]);
    if ((((character->body_turn - angle) < 0.0f) ? (-(character->body_turn - angle))
                                                : (character->body_turn - angle)) < 4.0142574f) {
        angle = (angle > 0.5235988f) ? (0.5235988f) : ((angle < (-0.5235988f)) ? (-0.5235988f) : (angle));
        rate = get_rate(is_reset, weight, step);
        character->body_turn = (character->body_turn * (1.0f - rate)) + (angle * rate);
    }
    slope = get_slope(direction);
    slope = (-0.2617994f) * ((slope > 1.0f) ? (1.0f) : ((slope < (-0.3f)) ? (-0.3f) : (slope)));
    rate = get_rate(is_reset, weight, step);
    character->body_pitch = (character->body_pitch * (1.0f - rate)) + (slope * rate);
    motion_float_angles_to_quaternion(&rotation, angles[0], character->body_turn, angles[2]);
    lerp_motion_quaternion_shortest_arc(weight, &joint->rotation, &joint->rotation, &rotation);
    write_motion_matrix_from_quaternion(joint, &joint->rotation, &joint->position);
    save_vu_matrix_and_load_optional(matrix);
    apply_quaternion_transform_to_vu_matrix(&joint->rotation,
                                            &pose->skeleton->bones[character->joints->head].position);
    invert_affine_matrix_or_current_vu_transform(0);
    transform_point(&target, direction);
    vu_restore_transform();
    joint = pose->joints[character->joints->head];
    weight = (((character->look_weight - 0.5f) > 0.0f) ? (character->look_weight - 0.5f) : (0.0f)) * 2.0f;
    angle = atan2f(direction[0], direction[2]);
    if ((((character->head_turn - angle) < 0.0f) ? (-(character->head_turn - angle))
                                                : (character->head_turn - angle)) < 4.0142574f) {
        angle = (angle > 0.6981317f) ? (0.6981317f) : ((angle < (-0.6981317f)) ? (-0.6981317f) : (angle));
        rate = get_rate(is_reset, weight, step);
        character->head_turn = (character->head_turn * (1.0f - rate)) + (angle * rate);
    }
    slope = get_slope(direction);
    slope = ((slope > 1.0f) ? (1.0f) : ((slope < (-0.3f)) ? (-0.3f) : (slope))) * (-0.6981317f);
    rate = get_rate(is_reset, weight, step);
    character->head_pitch = (character->head_pitch * (1.0f - rate)) + (slope * rate);
    motion_quaternion_to_euler_angles(&angles[0], &angles[1], &angles[2], &joint->rotation);
    motion_float_angles_to_quaternion(&rotation, character->head_pitch, character->head_turn, angles[2]);
    lerp_motion_quaternion_shortest_arc(weight, &joint->rotation, &joint->rotation, &rotation);
    write_motion_matrix_from_quaternion(joint, &joint->rotation, &joint->position);
}
