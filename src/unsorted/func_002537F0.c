#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Motion {
    u8 unknown_00[8];

    struct {
        u8 unknown_00[0x40];
        Vector *transform;
    } *pose;

    u8 unknown_0C[0xC];
    s32 meshes;
} Motion;

typedef struct Entry {
    s32 unknown_00;
    Motion *motion;
    u8 unknown_08[0x18];
} Entry;

typedef struct Factory {
    u8 unknown_00[0x14];
    Entry *entries;
} Factory;

typedef struct Part {
    u8 unknown_00[0x50];
} Part;

typedef struct Body {
    u8 unknown_00[0x14];
    Part *parts;
} Body;

typedef struct Model {
    Factory **factory;
    Body *body;
} Model;

typedef struct Textures {
    u8 unknown_00[0x5C];
    u8 *data;
    s32 flags;
} Textures;

typedef struct Actor {
    u8 unknown_0000[0xB7C];
    Textures **textures;
    u8 unknown_0B80[8];
    Model *model;
    u8 unknown_0B8C[0x7C4];
    s32 side;
    u8 unknown_1354[0x9A8];
    s32 character;
} Actor;

typedef struct Shape {
    u8 unknown_00[0x20];
    s16 bank, index;
} Shape;

typedef struct Shot {
    u8 unknown_00[4];
    s16 flags;
    Actor *actor;
    Shape *shape;
    Vector unknown_10;
    Vector position;
    Vector velocity;
    u8 unknown_40[4];
    u8 *effect;
    s32 part;
} Shot;

typedef struct Eye {
    Vector position;
    u8 unknown_10[0x24];
    f32 angle;
} Eye;

typedef struct Render {
    u8 unknown_000[0x60];
    f32 transform[4][4];
    u8 unknown_0A0[0x1C4];
    Eye *eye;
} Render;

typedef struct Carried {
    s32 part;
    s32 entry;
} Carried;

typedef struct Meshes {
    Part *body;
    s32 carried;
} Meshes;

extern Render *g_render_data_base;
extern f32 g_mode_vu_render_state_context_003A7000[4][4];
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_00427980;
extern u8 D_00422420[];
extern void apply_quaternion_transform_to_vu_matrix(void *, void *);
extern void build_half_angle_quaternion(void *, void *, void *);
extern void copy_global_render_float_quad(Vector4 *);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern s32 find_motion_factory_entry(void *, void *);
extern void func_0013EA90(s32);
extern void func_0020C300(void);
extern void func_0020C3C0(void *);
extern s32 func_0020D360(s32, s32, s32);
extern u8 *func_0020D630(s32, s32, s32);
extern void motion_float_angles_to_quaternion(void *, f32, f32, f32);
extern void multiply_quaternion_xyzw(void *, void *, void *);
extern f32 normalize_xyz_copy_and_return_length(void *, void *);
extern void pop_vu_register_states(s32);
extern void push_vu_register_state(void *);
extern f32 scale_angle_by_distance(void *, void *, f32);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void set_resource_translation_context(u8 *, s32);
extern void update_render_state_words(s32, s32, s32, s32, s32);
extern void update_render_value_pair_a(s32, s64);

static inline void use_shape(s32 side, Shape *shape)
{
    u8 *textures = func_0020D630(side, shape->bank, shape->index);
    set_resource_translation_context(textures, func_0020D360(side, shape->bank, shape->index));
}

static inline void set_angle(void *position)
{
    Eye *eye = g_render_data_base->eye;

    D_00427980 = eye != NULL ? scale_angle_by_distance(position, eye, eye->angle) : D_00427980;
}

static inline void apply_pose(s32 entry, Entry *entries)
{
    Vector *transform = entries[entry].motion->pose->transform;

    apply_quaternion_transform_to_vu_matrix(transform, &transform[1]);
}

/* Draws a character that flies as a shot, with the object it carries. */
void func_002537F0(Shot *shot)
{
    Actor *actor = shot->actor;
    Shape *shape = shot->shape;
    s32 side = actor->side;
    Meshes meshes;
    Carried carried;
    Vector axis;
    f32 direction[4];
    f32 rotation[4];
    f32 half_turn[4];

    if (shot->flags & 0x4000)
        return;
    push_vu_register_state(NULL);
    axis.x = 1.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
    axis.w = 1.0f;
    normalize_xyz_copy_and_return_length(direction, &shot->velocity);
    build_half_angle_quaternion(rotation, &axis, direction);
    motion_float_angles_to_quaternion(half_turn, 180.0f, 0.0f, 0.0f);
    multiply_quaternion_xyzw(rotation, rotation, half_turn);
    apply_quaternion_transform_to_vu_matrix(rotation, &shot->position);
    if (actor->character == 28) {
        Vector4 color = {0.0f, 0.0f, 0.0f, 1.0f};
        f32 places[2][4];
        s32 *entry = &carried.entry;
        Entry *entries;

        carried.part = shot->part;
        entries = (*actor->model->factory)->entries;
        *entry = find_motion_factory_entry(actor->model->body, D_00422420);
        meshes.body = &actor->model->body->parts[carried.part];
        meshes.carried = entries[*entry].motion->meshes;
        g_mode_render_context_reset_word_00427EB8 = 0;
        set_resource_translation_context((*actor->textures)->data, (*actor->textures)->flags);
        push_vu_register_state(NULL);
        vu_store_position(places[0]);
        update_render_state_words(0x20000000, 0, 0, 0x20000000, 0);
        update_render_value_pair_a(1, 0x42);
        func_0013EA90((s32)meshes.body);
        apply_pose(*entry, entries);
        vu_store_position(places[1]);
        func_0013EA90(meshes.carried);
        update_render_value_pair_a(1, 0x44);
        update_render_state_words(0, 0x20000000, 0, 0, 0);
        copy_vu_matrix_stack_top_or_load(NULL);
        set_angle(places[0]);
        copy_global_render_float_quad(&color);
        update_render_state_words(0x13C00720, 0, 0, 0x10400200, 0);
        func_0013EA90((s32)meshes.body);
        apply_pose(*entry, entries);
        set_angle(places[1]);
        func_0013EA90(meshes.carried);
        set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
        update_render_state_words(0, 0x13C00720, 0, 0, 0);
    }
    pop_vu_register_states(2);
    if (shot->effect != NULL) {
        use_shape(side, shape);
        push_vu_register_state(NULL);
        vu_load_transform(g_render_data_base->transform);
        vu_translate(&shot->position);
        func_0020C3C0(NULL);
        vu_load_transform(g_mode_vu_render_state_context_003A7000);
        vu_translate(&shot->position);
        dispatch_descriptor_record_phase_callbacks(shot->effect);
        pop_vu_register_states(1);
        func_0020C300();
    }
}
