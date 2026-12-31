#include "m2c_prelude.h"
#include "vu_inline.h"
#include "task_callback.h"

typedef struct Track {
    s32 current;
    s32 unknown_04;
    f32 time;
    f32 limit;
    u8 *records;
} Track;

typedef struct Clip {
    u8 unknown_00[0x68];
    s32 length;
} Clip;

typedef struct Resource {
    u8 unknown_00[0x14];
    Clip *clip;
} Resource;

typedef struct Motion {
    u8 unknown_000[0x418];
    s32 count;
    Track track;
    u8 unknown_430[0x3C];
    Resource *resource;
} Motion;

extern u8 D_0055EC10[], D_0055EDB0[], D_0055ED70[], g_mode_vu_render_state_context_003A7000[];
extern f32 D_0042803C;
extern void fill_default_view_projection_parameters(f32 *);
extern void configure_view_projection_state(f32 *, f32, f32);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern void update_motion_parameter_sets(void *, u32);
extern void apply_motion_object_blend(void *, f32, f32);
extern void install_character_transform_resource_context(void *);
extern void func_00298270(void);
extern void func_002C7920(void *);
extern void func_00297060(void);
extern void push_vu_register_state(void *);
extern void func_00296EF0(void);
extern void func_002C74F0(void);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);

typedef struct Flight {
    f32 time;
    f32 x[2];
    f32 y[2];
    f32 z[2];
} Flight;

extern Flight D_0055ED08;
extern u8 *D_0055ECC4[], *D_0055ECF8[];
extern f32 D_004280AC, D_0055FA10[], D_004960D0[];
extern void func_0013C200(s32);
extern s32 func_001347C0(s32);
extern void prepare_and_draw_character_components(s32, s32);
extern void func_002C7560(void);
extern void func_00297CE0(void);
extern void func_00299A20(void);
extern f32 distance_between_xyz_points(void *, void *);
extern void begin_fade_increment_with_callbacks(s32, void *, s32);
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void *memset(void *, s32, s32);
extern void func_002C7BD0(void *);

typedef struct State {
    s32 model;
    Motion *motion;
    s32 number;
    f32 length, time, blend;
    s32 lights;
} State;

extern State D_0055ECC8;

typedef struct Pose {
    u8 unknown_00[0x30];
    s32 unknown_30, unknown_34, unknown_38, unknown_3C;
} Pose;

static inline void select_motion(Motion *motion, s32 number)
{
    Track *track = &motion->track;
    s32 i;
    if (track->current != number) {
        for (i = 0; i < motion->count; i++) {
            ((Pose *)track->records)[i].unknown_30 = -1;
            ((Pose *)track->records)[i].unknown_34 = -1;
            ((Pose *)track->records)[i].unknown_38 = -1;
        }
        track->limit = -1.0f;
    }
    track->current = number;
}

static inline f32 advance_blend(void)
{
    f32 weight;
    f32 blend = D_0055ECC8.blend;
    if (!(blend <= D_0042803C)) {
        weight = D_0042803C / D_0055ECC8.blend;
        D_0055ECC8.blend -= D_0042803C;
    } else {
        weight = 1.0f;
        D_0055ECC8.blend = 0.0f;
    }
    return weight;
}

typedef struct Request {
    u8 unknown_00[0x10];
    s32 mode;
    s32 enabled;
    u8 unknown_18[4];
    void *callback;
    u8 unknown_20[0x10];
} Request;

static inline void play_sound(s32 bank, s32 number)
{
    func_00145200(bank, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(bank, 0, number, 0);
}

static inline void start_motion(s32 number)
{
    Motion *motion = D_0055ECC8.motion;

    D_0055ECC8.number = number;
    D_0055ECC8.time = 0.0f;
    D_0055ECC8.length = motion->resource->clip->length;
    D_0055ECC8.blend = 0.0f;
}

static inline void start_flight(f32 x, f32 y, f32 z)
{
    D_0055ED08.y[1] = (2400.0f + y) / 100.0f;
    D_0055ED08.y[0] = -0.24f;
    D_0055ED08.z[1] = z / 100.0f;
    D_0055ED08.x[1] = 4.0f * x / 100.0f;
    D_0055ED08.z[0] = 0.0f;
    D_0055ED08.x[0] = -4.0f * x / 10000.0f;
    D_0055ED08.time = 0.0f;
}

/* Draws a hyper scene and, when its motion ends, starts the flight to the other fighter. */
void func_00299D90(void *task)
{
    Request request;
    f32 parameters[24];
    f32 start[4];
    f32 end[4];
    f32 height;
    f32 distance;
    f32 side;

    fill_default_view_projection_parameters(parameters);
    configure_view_projection_state(parameters, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
    select_motion(D_0055ECC8.motion, D_0055ECC8.number);
    D_0055ECC8.motion->track.time = D_0055ECC8.time;
    update_motion_parameter_sets(D_0055ECC8.motion, 0);
    apply_motion_object_blend(D_0055ECC8.motion, 0.0f, advance_blend());
    install_character_transform_resource_context(D_0055ECC8.motion);
    func_00298270();
    func_002C7920(D_0055EC10);
    func_00297060();
    push_vu_register_state(D_0055EDB0);
    func_00296EF0();
    func_002C74F0();
    pop_vu_register_states(1);
    push_vu_register_state(D_0055ED70);
    rotate_loaded_vu_matrix_pair_about_y(0x8000);
    func_0013C200(D_0055ECC8.lights);
    func_001347C0(0);
    prepare_and_draw_character_components(D_0055ECC8.model, 1);
    func_002C7560();
    pop_vu_register_states(1);
    D_0055ECC8.time += D_0042803C;
    if (!(D_0055ECC8.time < D_0055ECC8.length)) {
        start_motion(0x10006);
        side = 300.0f;
        vu_copy(start, D_0055ECC4[0] + 0x11C0);
        vu_copy(end, D_0055ECF8[0] + 0x10);
        height = end[1] - start[1];
        start[1] = 0.0f;
        end[1] = 0.0f;
        distance = distance_between_xyz_points(start, end);
        if (!(D_0055FA10[0] <= 0.5f * D_004280AC))
            side = -side;
        start_flight(side, height, distance);
        begin_fade_increment_with_callbacks(10, func_00297CE0, 0);
        set_task_callback(task, func_00299A20);
        play_sound(1, 8);
        memset(&request, 0, 0x30);
        request.enabled = 0;
        request.callback = D_0055EC10;
        request.mode = 4;
        func_002C7BD0(&request);
    }
}
