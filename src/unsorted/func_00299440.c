#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Part {
    u8 unknown_00[0x30];
    s32 keys[3];
    s32 unknown_3C;
} Part;

typedef struct State {
    s32 motion;
    s32 unknown_04;
    f32 time;
    f32 phase;
    Part *parts;
} State;

typedef struct Model {
    u8 unknown_000[0x418];
    s32 part_count;
    State state;
} Model;

extern u8 *D_0055ECC4[];
extern void *D_0055ECC8[];
extern Model *volatile D_0055ECCC[];
extern s32 D_0055ECD0[];
extern f32 D_0055ECD4[], D_0055ECD8[], D_0055ECDC[];
extern s32 D_0055ECE0[];
extern u8 *D_0055ECF8[];
extern u8 D_0055ED70[], D_0055EDB0[];
extern f32 D_0042803C;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void apply_motion_object_blend(Model *, f32, f32);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void configure_view_projection_state(f32 *, f32, f32);
extern void fill_default_view_projection_parameters(f32 *);
extern void func_001347C0(s32);
extern void func_0013C200(s32);
extern void func_00296EF0(void);
extern void func_00297060(void);
extern void func_00298270(void);
extern void install_character_transform_resource_context(Model *);
extern f32 length_xyz(f32 *);
extern void pop_vu_register_states(s32);
extern void prepare_and_draw_character_components(void *, s32);
extern void push_vu_register_state(void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern void update_motion_parameter_sets(Model *, s32);

static inline void set_motion(Model *model, s32 motion)
{
    State *state = &model->state;
    s32 i;

    if (state->motion != motion) {
        for (i = 0; i < model->part_count; i++) {
            state->parts[i].keys[0] = -1;
            state->parts[i].keys[1] = -1;
            state->parts[i].keys[2] = -1;
        }
        state->phase = -1.0f;
    }
    state->motion = motion;
}

static inline void set_time(f32 time)
{
    D_0055ECCC[0]->state.time = time;
}

static inline f32 step_blend(void)
{
    f32 blend = D_0055ECDC[0];

    if (blend > D_0042803C) {
        blend = D_0042803C / blend;
        D_0055ECDC[0] -= D_0042803C;
    } else {
        blend = 1.0f;
        D_0055ECDC[0] = 0.0f;
    }
    return blend;
}

/* Moves and draws the character that walks over the story map. */
void func_00299440(void)
{
    f32 offset[4];
    f32 projection[24];
    f32 height;

    fill_default_view_projection_parameters(projection);
    configure_view_projection_state(projection, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
    set_motion(D_0055ECCC[0], D_0055ECD0[0]);
    set_time(D_0055ECD8[0]);
    update_motion_parameter_sets(D_0055ECCC[0], 0);
    apply_motion_object_blend(D_0055ECCC[0], 0.0f, step_blend());
    install_character_transform_resource_context(D_0055ECCC[0]);
    D_0055ECD8[0] += D_0042803C;
    if (!(D_0055ECD8[0] <= D_0055ECD4[0] - 1.0f))
        D_0055ECD8[0] = D_0055ECD4[0] - 1.0f;
    vu_subtract(offset, D_0055ECF8[0] + 0x10, D_0055ECC4[0] + 0x11C0);
    offset[1] = 0.0f;
    height = length_xyz(offset);
    height *= D_0055ECD8[0] / D_0055ECD4[0];
    height *= 0.25f;
    func_00298270();
    func_00297060();
    push_vu_register_state(D_0055EDB0);
    func_00296EF0();
    pop_vu_register_states(1);
    push_vu_register_state(D_0055ED70);
    compose_vu_translation_from_three_axes(0.0f, 0.0f, -height);
    rotate_loaded_vu_matrix_pair_about_y(0x8000);
    func_0013C200(D_0055ECE0[0]);
    func_001347C0(0);
    prepare_and_draw_character_components(D_0055ECC8[0], 1);
    pop_vu_register_states(1);
}
