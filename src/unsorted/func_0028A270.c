#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Position;

typedef struct Light {
    u8 unknown_00[0x10];
    Position position;
    Position direction;
    s16 kind;
    u16 flags;
} Light;

typedef struct Lamp {
    Light *light;
    u8 unknown_04[0xC];
    f32 position[3];
    u8 unknown_1C[4];
    f32 radius;
    u8 unknown_24[0xC];
} Lamp;

typedef struct Slot {
    u8 unknown_00[0x30];
    s32 keys[3];
    u8 unknown_3C[4];
} Slot;

typedef struct Track {
    u8 unknown_00[8];
    s32 length;
} Track;

typedef struct Motion {
    u8 unknown_00[0x14];
    Track *track;
} Motion;

typedef struct Playback {
    s32 id;
    u8 unknown_04[4];
    f32 frame;
    f32 previous;
    Slot *slots;
} Playback;

typedef struct Model {
    u8 unknown_000[0x418];
    s32 count;
    Playback playback;
    u8 unknown_430[0x3C];
    Motion *motion;
} Model;

typedef struct Scene {
    u8 unknown_000[8];
    void *file;
    u8 unknown_00C[4];
    void *names;
    u8 unknown_014[0xCC];
    void *resource;
    Model *model;
    u8 unknown_0E8[8];
    Position matrices[8];
    Lamp lamps[4];
    u8 unknown_230[4];
    s32 length;
} Scene;

extern Position D_00434750;
extern void *initialize_resource_descriptor(void *, void *);
extern Model *create_motion_object(void *, s32, void *);
extern void populate_object_resource_match_indices(Model *, s32, void *);
extern void apply_render_parameter_pair_if_second_nonzero(Model *, f32, f32);
extern Light *allocate_transform_record(void);
extern void build_transform_scene_matrix_vectors(Position *, f32 *, s32);
extern void set_render_context_mode(s32);
extern void set_render_control_flag_0x80(s32);

static inline void copy_to(void *source, void *target)
{
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(target)
    }
}

static inline void set_motion(Model *model, s32 id)
{
    Playback *playback = &model->playback;
    s32 i;

    if (playback->id != id) {
        for (i = 0; i < model->count; i++) {
            playback->slots[i].keys[0] = -1;
            playback->slots[i].keys[1] = -1;
            playback->slots[i].keys[2] = -1;
        }
        playback->previous = -1.0f;
    }
    playback->id = id;
}

static inline void set_frame(Model *model, f32 frame)
{
    model->playback.frame = frame;
}

static inline s32 get_length(Model *model, s32 motion, s32 track)
{
    return (&model->motion)[motion]->track[track].length;
}

static inline void set_ambient(Position *color)
{
    copy_to(color, &D_00434750);
    D_00434750.w = 0.0f;
}

static inline void set_light_position(Light *light, Position *position)
{
    vu_copy(&light->position, position);
}

static inline void set_light_direction(Light *light, Position *direction)
{
    copy_to(direction, &light->direction);
}

static inline void set_light_kind(Light *light, s16 kind)
{
    light->kind = kind;
}

static inline void add_light_flags(Light *light, u16 flags)
{
    if (flags & 0x30)
        light->flags &= 0xFFCF;
    light->flags |= flags;
}

static inline void set_lamp(Lamp *lamp, f32 x, f32 y, f32 z, f32 radius)
{
    lamp->position[0] = x;
    lamp->position[1] = y;
    lamp->position[2] = z;
    lamp->radius = radius;
}

void func_0028A270(Scene *scene)
{
    s32 i;

    scene->resource = initialize_resource_descriptor(scene->file, 0);
    scene->model = create_motion_object(scene->resource, 0, 0);
    populate_object_resource_match_indices(scene->model, 0, scene->names);
    scene->length = get_length(scene->model, 0, 0);
    set_motion(scene->model, 0x10000);
    set_frame(scene->model, 0.0f);
    apply_render_parameter_pair_if_second_nonzero(scene->model, 0.0f, 1.0f);
    {
        Position position = {-0.8f, -0.8f, -0.8f, 1.0f};
        Position direction = {0.5f, 0.5f, 0.5f, 1.0f};
        Position color = {0.8f, 0.8f, 0.8f, 1.0f};

        for (i = 0; i < 4; i++) {
            Lamp *lamp = &scene->lamps[i];

            set_lamp(lamp, 0.0f, 0.0f, 0.0f, 5.0f);
            lamp->light = allocate_transform_record();
            set_ambient(&color);
            set_light_position(lamp->light, &position);
            set_light_direction(lamp->light, &direction);
            set_light_kind(lamp->light, 0);
            add_light_flags(lamp->light, (0x100 << i) | 3);
            build_transform_scene_matrix_vectors(scene->matrices, lamp->position, 0);
        }
    }
    set_render_context_mode(1);
    set_render_control_flag_0x80(0);
}
