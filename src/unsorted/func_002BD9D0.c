#include "m2c_prelude.h"

#define KEY_INSERT 0x49
#define KEY_PAGE_UP 0x4B
#define KEY_DELETE 0x4C
#define KEY_PAGE_DOWN 0x4E
#define KEY_RIGHT 0x4F
#define KEY_LEFT 0x50
#define KEY_DOWN 0x51
#define KEY_UP 0x52
#define KEY_PAD_2 0x5A
#define KEY_PAD_4 0x5C
#define KEY_PAD_6 0x5E
#define KEY_PAD_7 0x5F
#define KEY_PAD_8 0x60
#define KEY_PAD_9 0x61

typedef struct Keyboard {
    u8 keys[0x101];
    u8 modifiers;
} Keyboard;

typedef struct Placement {
    f32 x, y, z, scale;
    s32 pitch, yaw, roll;
} Placement;

typedef struct Viewer {
    void *model;
    u8 unknown_04[0xC];
    u8 transform[0x40];
    u8 projection[0x60];
    u16 state;
    u16 side;
    s16 character;
    s16 color;
    s32 unknown_B8;
    f32 slide;
    f32 fade;
    Placement placement;
} Viewer;

typedef struct Task {
    u8 unknown_00[0x30];
    Viewer *viewer;
} Task;

typedef struct Ease {
    f32 value, goal, step;
} Ease;

extern Keyboard *D_00427F24;
extern Placement D_00411300[][2];
extern Placement D_00411CA0[2];
extern Ease D_00571650[2];
extern f32 D_0042803C, D_00427980;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern const char D_00426338[], D_00426350[], D_00426370[], D_00426390[];
extern const char D_004263B0[], D_004263D0[], D_004263F0[], D_00426410[];
extern void func_0012F650(s32, s32, const char *, ...);
extern void func_001327B0(void *, s32, f32, f32);
extern void func_0013BFB0(s32);
extern void func_0013C200(s32);
extern void func_002A4150(void *, f32);
extern void func_002A4390(void *, f32);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void compute_projection_scale_and_apply_view(void *, void *, f32);
extern void configure_view_projection_state(void *, f32, f32);
extern void fill_default_view_projection_parameters(void *);
extern void initialize_identity_matrix(void *);
extern void initialize_shared_render_vector_state(void);
extern void mask_and_set_render_feature_flags(s32, s32);
extern void pop_vu_register_states(s32);
extern void push_vu_register_state(void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void scale_active_vu_matrix_xyz_from_scalars(f32, f32, f32);
extern f32 scale_angle_by_distance(const f32 *, const f32 *, f32);
extern void set_weighted_vec4_state(void *);
extern void transform_four_vectors_with_two_global_matrices(void *);
extern void update_derived_render_direction(f32 *);

static inline s32 get_modifiers(s32 mask)
{
    if (D_00427F24 == NULL)
        return 0;
    return D_00427F24->modifiers & mask;
}

static inline s32 is_key_down(s32 key)
{
    if (D_00427F24 == NULL)
        return 0;
    return D_00427F24->keys[key];
}

static inline void step_fade(Viewer *viewer)
{
    if (viewer->fade != 0.0f) {
        viewer->fade -= 0.125f * D_0042803C;
        if (viewer->fade < 0.0f)
            viewer->fade = 0.0f;
    }
}

static inline void step_slide(Viewer *viewer)
{
    if (viewer->state == 3) {
        viewer->slide = 0.0f;
    } else if (viewer->state == 2) {
        if (viewer->slide > 0.0f) {
            viewer->slide -= 2.0f * D_0042803C;
            if (viewer->slide < 0.0f)
                viewer->slide = 0.0f;
        }
    } else if (viewer->state == 4) {
        if (viewer->slide < 20.0f) {
            viewer->slide += 2.0f * D_0042803C;
            if (viewer->slide > 20.0f)
                viewer->slide = 20.0f;
        }
    }
}

static inline s32 is_selected(u16 side)
{
    s32 selected = 0;

    if (get_modifiers(0x10)) {
        if (side != 0)
            selected = 1;
    } else if (get_modifiers(1)) {
        if (side == 0)
            selected = 1;
    }
    return selected;
}

static inline void adjust_placement(Placement *placement)
{
    if (is_key_down(KEY_RIGHT))
        placement->x += 0.2f;
    else if (is_key_down(KEY_LEFT))
        placement->x -= 0.2f;
    else if (is_key_down(KEY_UP))
        placement->y += 0.2f;
    else if (is_key_down(KEY_DOWN))
        placement->y -= 0.2f;
    else if (is_key_down(KEY_INSERT))
        placement->z += 1.0f;
    else if (is_key_down(KEY_DELETE))
        placement->z -= 1.0f;
    else if (is_key_down(KEY_PAGE_UP))
        placement->scale += 0.01f;
    else if (is_key_down(KEY_PAGE_DOWN))
        placement->scale -= 0.01f;
    else if (is_key_down(KEY_PAD_2))
        placement->pitch += 0x10F;
    else if (is_key_down(KEY_PAD_8))
        placement->pitch -= 0x10F;
    else if (is_key_down(KEY_PAD_4))
        placement->yaw += 0x10F;
    else if (is_key_down(KEY_PAD_6))
        placement->yaw -= 0x10F;
    else if (is_key_down(KEY_PAD_7))
        placement->roll += 0x10F;
    else if (is_key_down(KEY_PAD_9))
        placement->roll -= 0x10F;
    placement->pitch &= 0xFFFF;
    placement->yaw &= 0xFFFF;
    placement->roll &= 0xFFFF;
}

static inline void print_placement(Placement *placement, f32 column)
{
    func_0012F650(column, 5, D_00426338);
    func_0012F650(column, 6, D_00426350, placement->x);
    func_0012F650(column, 7, D_00426370, placement->y);
    func_0012F650(column, 8, D_00426390, placement->z);
    func_0012F650(column, 9, D_004263B0, placement->scale);
    func_0012F650(column, 10, D_004263D0, placement->pitch);
    func_0012F650(column, 11, D_004263F0, placement->yaw);
    func_0012F650(column, 12, D_00426410, placement->roll);
}

static inline void store_placement(Viewer *viewer, u16 side)
{
    if (viewer->character >= 0) {
        D_00411300[viewer->character][side].x = viewer->placement.x;
        D_00411300[viewer->character][side].y = viewer->placement.y;
        D_00411300[viewer->character][side].z = viewer->placement.z;
        D_00411300[viewer->character][side].scale = viewer->placement.scale;
        D_00411300[viewer->character][side].pitch = (u16)viewer->placement.pitch;
        D_00411300[viewer->character][side].yaw = (u16)viewer->placement.yaw;
        D_00411300[viewer->character][side].roll = (u16)viewer->placement.roll;
    } else {
        D_00411CA0[side].x = viewer->placement.x;
        D_00411CA0[side].y = viewer->placement.y;
        D_00411CA0[side].z = viewer->placement.z;
        D_00411CA0[side].scale = viewer->placement.scale;
        D_00411CA0[side].pitch = (u16)viewer->placement.pitch;
        D_00411CA0[side].yaw = (u16)viewer->placement.yaw;
        D_00411CA0[side].roll = (u16)viewer->placement.roll;
    }
}

static inline void step_ease(Ease *ease)
{
    if (ease->step) {
        ease->value += D_0042803C * ease->step;
        if (ease->step > 0.0f) {
            if (ease->value > ease->goal) {
                ease->value = ease->goal;
                ease->step = 0.0f;
            }
        } else {
            if (ease->value < ease->goal) {
                ease->value = ease->goal;
                ease->step = 0.0f;
            }
        }
    }
}

static inline void set_tint(f32 red, f32 green, f32 blue, f32 alpha)
{
    f32 color[4];

    color[0] = red;
    color[1] = green;
    color[2] = blue;
    color[3] = alpha;
    if (color[3] > 0.0f) {
        set_weighted_vec4_state(color);
        mask_and_set_render_feature_flags(-1, 2);
    }
}

/* Draws the character on the choice screen; a debug keyboard can move it. */
void func_002BD9D0(Task *task)
{
    Viewer *viewer = task->viewer;
    u16 side = viewer->side;
    f32 position[4];
    f32 origin[4];
    u8 projection[0x60];
    f32 direction[4];

    step_fade(viewer);
    step_slide(viewer);
    if (is_selected(side)) {
        adjust_placement(&viewer->placement);
        print_placement(&viewer->placement, side * 32 + 3);
        store_placement(viewer, side);
    }
    push_vu_register_state(0);
    initialize_identity_matrix(0);
    func_001327B0(viewer->projection, 0, 0.0f, 0.0f);
    compute_projection_scale_and_apply_view(viewer->projection, viewer->transform, 480.0f);
    transform_four_vectors_with_two_global_matrices(0);
    compose_vu_translation_from_three_axes(viewer->placement.x, viewer->placement.y, viewer->placement.z);
    compose_vu_translation_from_three_axes(side ? viewer->slide : -viewer->slide, 0.0f, 0.0f);
    scale_active_vu_matrix_xyz_from_scalars(viewer->placement.scale, viewer->placement.scale,
                                            viewer->placement.scale);
    func_0013BFB0(viewer->placement.pitch);
    func_0013C200(viewer->placement.roll);
    rotate_loaded_vu_matrix_pair_about_y(viewer->placement.yaw);
    initialize_shared_render_vector_state();
    direction[2] = 1.0f;
    direction[3] = 1.0f;
    direction[0] = 0.0f;
    direction[1] = 0.0f;
    update_derived_render_direction(direction);
    position[0] = viewer->placement.x;
    position[1] = viewer->placement.y;
    position[2] = viewer->placement.z;
    position[3] = 1.0f;
    origin[3] = 1.0f;
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    D_00427980 = scale_angle_by_distance(position, origin, 0.78539816f);
    mask_and_set_render_feature_flags(-1, 4);
    func_002A4390(viewer->model, 1.0f);
    if (viewer->fade != 0.0f)
        set_tint(1.0f, 1.0f, 1.0f, viewer->fade <= 1.0f ? viewer->fade : 2.0f - viewer->fade);
    else {
        step_ease(&D_00571650[side]);
        set_tint(0.0f, 0.0f, 0.0f, 1.0f - D_00571650[side].value);
    }
    func_002A4150(viewer->model, 1.0f);
    set_weighted_vec4_state(0);
    mask_and_set_render_feature_flags(-3, 0);
    initialize_shared_render_vector_state();
    fill_default_view_projection_parameters(projection);
    configure_view_projection_state(projection, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(g_mode_vu_render_state_context_003A7000);
    pop_vu_register_states(1);
}
