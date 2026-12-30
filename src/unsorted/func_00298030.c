#include "m2c_prelude.h"

typedef struct Track { s32 current; s32 unknown_04; f32 time; f32 limit; u8 *records; } Track;
typedef struct Motion { u8 unknown_00[0x418]; s32 count; Track track; } Motion;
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
extern void func_0013C200(s32);
extern s32 func_001347C0(s32);
extern void prepare_and_draw_character_components(s32, s32);
extern void func_002C7560(void);
typedef struct State { s32 model; Motion *motion; s32 number; f32 length, time, blend; s32 lights; } State;
extern State D_0055ECC8;
typedef struct Pose { u8 unknown_00[0x30]; s32 unknown_30, unknown_34, unknown_38, unknown_3C; } Pose;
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
    if (D_0055ECC8.blend <= D_0042803C) {
        weight = 1.0f;
        D_0055ECC8.blend = 0.0f;
    } else {
        weight = D_0042803C / D_0055ECC8.blend;
        D_0055ECC8.blend -= D_0042803C;
    }
    return weight;
}
void func_00298030(void)
{
    f32 parameters[24];
    fill_default_view_projection_parameters(parameters);
    configure_view_projection_state(parameters, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
    select_motion(D_0055ECC8.motion, D_0055ECC8.number);
    D_0055ECC8.motion->track.time = D_0055ECC8.time;
    update_motion_parameter_sets(D_0055ECC8.motion, 0);
    apply_motion_object_blend(D_0055ECC8.motion, 0.0f, advance_blend());
    install_character_transform_resource_context(D_0055ECC8.motion);
    D_0055ECC8.time += D_0042803C;
    while (D_0055ECC8.time > D_0055ECC8.length - 1.0f)
        D_0055ECC8.time -= D_0055ECC8.length - 1.0f;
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
}
