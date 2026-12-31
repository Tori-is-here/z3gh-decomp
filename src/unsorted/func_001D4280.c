#include "m2c_prelude.h"
#include "vu_inline.h"

typedef f32 Vector[4];
typedef Vector Matrix[4];

typedef struct Track {
    Matrix matrix;
    Vector position;
} Track;

typedef struct Pose {
    u8 unknown_00[8];
    Track *tracks[256];
} Pose;

/* One end of a bone: where it was, where it should be, and how it moves. */
typedef struct Body {
    Vector position;
    Vector target;
    Vector last_velocity;
    Vector velocity;
    Vector force;
} Body;

typedef struct Bone {
    Vector rest;
    Vector offset;
    u8 unknown_20[0x28];
    s16 index;
} Bone;

typedef struct Node {
    Matrix world;
    Body body;
    u8 unknown_090[0x30];
    Vector position;
    u8 unknown_0D0[0x50];
    struct Node *previous;
    struct Node *next;
    Bone *bone;
    s8 is_moved;
} Node;

typedef struct Settings {
    u8 unknown_00[0x18];
    s32 flags;
    u8 unknown_1C[4];
    Vector scale;
    u8 unknown_30[0x38];
    f32 damping;
    f32 weight;
} Settings;

extern s32 D_00428180;
extern Settings *D_00428188;
extern Node *D_0042818C;
extern Bone *D_00428190;
extern Pose *D_004281A0;
extern Body *D_004281A4;
extern Body *D_004281A8;
extern s32 D_004281AC;
extern Matrix *D_004279A0;
extern Matrix *D_004279B0;
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void invert_affine_matrix_or_current_vu_transform(void *);
extern void scale_vector4(f32, void *, const void *);
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(f32 *, f32 *, f32 *);
extern void motion_quaternion_to_euler_angles(f32 *, f32 *, f32 *, f32 *);
extern const f32 *get_shared_render_aux_vector(void);
extern f32 get_render_scalar_value(void);
extern f32 sinf(f32);
extern void func_001D3DF0(f32 *);
extern void func_001D3F40(void *, void *);
extern void func_001D3BE0(void);

static inline f32 get_distance(f32 a, f32 b)
{
    f32 distance = a - b;

    return distance < 0.0f ? -distance : distance;
}

static inline void add_vectors(void *a, void *b, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_copy_matrix(void *dst, void *src)
{
    asm volatile {
        lqc2 vf1, 0(src)
        lqc2 vf2, 0x10(src)
        lqc2 vf3, 0x20(src)
        lqc2 vf4, 0x30(src)
        sqc2 vf1, 0(dst)
        sqc2 vf2, 0x10(dst)
        sqc2 vf3, 0x20(dst)
        sqc2 vf4, 0x30(dst)
    }
}

static inline void add_offset(void *offset, void *vector, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(vector)
        lqc2 vf2, 0(offset)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void update_force(Body *body)
{
    Vector change __attribute__((aligned(16)));
    Settings *settings;

    vu_subtract(body->velocity, body->target, body->position);
    settings = D_00428188;
    vu_subtract(change, body->velocity, body->last_velocity);
    vu_add(body->force, body->force, change);
    scale_vector4(settings->damping, body->force, body->force);
}

static inline void move_body(Body *body, f32 *point)
{
    vu_copy(body->position, body->target);
    vu_copy(body->target, point);
    vu_copy(body->last_velocity, body->velocity);
    update_force(body);
}

static inline void add_gravity(f32 *force)
{
    Vector gravity __attribute__((aligned(16)));

    gravity[0] = 0.0f;
    gravity[1] = -0.027222225f * D_00428188->weight;
    gravity[2] = 0.0f;
    gravity[3] = 1.0f;
    vu_add(force, force, gravity);
}

static inline void add_wind(f32 *force)
{
    Vector wind __attribute__((aligned(16)));
    Settings *settings = D_00428188;
    f32 strength;

    D_004281AC++;
    strength = 0.5f + 0.5f * sinf(3.1415927f * (D_004281AC % 60 / 60.0f));
    vu_copy(wind, (void *)get_shared_render_aux_vector());
    scale_vector4(strength * (1.0f / settings->weight), wind, wind);
    add_vectors(force, wind, force);
}

void func_001D4280(void)
{
    Vector point __attribute__((aligned(16)));
    Vector direction __attribute__((aligned(16)));
    Vector goal __attribute__((aligned(16)));
    Vector force __attribute__((aligned(16)));
    Vector quaternion __attribute__((aligned(16)));
    Vector angles __attribute__((aligned(16)));
    Node *node;
    Settings *settings;
    Matrix *matrix;
    s32 is_moved;
    Body *body;
    Body *next;
    Pose *pose;
    Bone *bone;
    Matrix *parent;

    settings = D_00428188;
    node = D_0042818C;
    bone = D_00428190;
    pose = D_004281A0;
    matrix = D_004279A0;
    parent = D_004279B0;
    body = D_004281A4;
    next = D_004281A8;
    is_moved = 0;
    if (D_00428180 == 0) {
        Track *track = pose->tracks[bone->index];

        node->is_moved = 0;
        if (!(get_distance(track->position[0], bone->rest[0]) <= 0.001f) ||
            !(get_distance(track->position[1], bone->rest[1]) <= 0.001f) ||
            !(get_distance(track->position[2], bone->rest[2]) <= 0.001f) ||
            !(get_distance(track->position[3], bone->rest[3]) <= 0.001f)) {
            track = pose->tracks[bone->index];
            vu_copy(node->position, track->position);
            vu_copy_matrix(node->world, track->matrix);
            is_moved = 1;
            node->is_moved = is_moved;
        }
    } else {
        is_moved = node->is_moved;
    }
    save_vu_matrix_and_load_optional(parent);
    vu_translate(bone->offset);
    transform_vectors_with_vu_matrix(node);
    vu_store_transform(matrix);
    vu_store_position(point);
    vu_restore_transform();
    if (node->previous == NULL)
        move_body(body, point);
    if (is_moved == 0 && (node->next != NULL || (settings->flags & 0x10))) {
        vu_subtract(direction, next->target, body->position);
        vu_negate(force, body->velocity);
        if (!(settings->flags & 8))
            add_gravity(force);
        func_001D3DF0(force);
        add_wind(force);
        add_vectors(force, next->force, force);
        scale_vector4(get_render_scalar_value(), force, force);
        add_offset(force, direction, goal);
        save_vu_matrix_and_load_optional(matrix);
        invert_affine_matrix_or_current_vu_transform(NULL);
        vu_transform_direction(direction, direction);
        vu_transform_direction(goal, goal);
        vu_restore_transform();
        normalize_vector3_in_place(direction);
        normalize_vector3_in_place(goal);
        build_half_angle_quaternion(quaternion, direction, goal);
        motion_quaternion_to_euler_angles(&angles[0], &angles[1], &angles[2], quaternion);
        vu_copy(next->position, next->target);
        vu_multiply(angles, angles, settings->scale);
        func_001D3F40(angles, NULL);
        func_001D3BE0();
        update_force(next);
    }
}
