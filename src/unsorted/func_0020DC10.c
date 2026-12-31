#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Track {
    u8 unknown_00[0x60];
    f32 scale[4];
} Track;

typedef struct Motion {
    u8 unknown_000[8];
    Track *tracks[0x100];
    f32 (*matrices)[4][4];
    s32 matrix_index;
    u8 unknown_410[8];
    s32 count;
} Motion;

typedef struct Camera {
    f32 position[4];
    u8 unknown_10[0x24];
    f32 angle;
} Camera;

typedef struct Scene {
    u8 unknown_000[0x264];
    Camera *camera;
} Scene;

typedef struct Effect {
    f32 offset[4];
    u8 unknown_0010[0x20];
    f32 color[4];
    f32 matrix[4][4];
    u8 unknown_0080[8];
    void *textures;
    u8 unknown_008C[0x10];
    Motion *motion;
    u8 unknown_00A0[0x2044];
    s32 texture_flags;
    u8 unknown_20E8[4];
    s32 flags;
    u8 unknown_20F0[0x30];
    f32 unknown_2120, unknown_2124;
    f32 alpha;
    u8 unknown_212C[4];
    f32 scale;
    u8 unknown_2134[8];
    s32 track;
} Effect;

extern Scene *g_render_data_base;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_00427980;
extern f32 D_0044AAB8[], D_0044AAF8[];
extern void apply_motion_object_blend(Motion *, f32, f32);
extern void prepare_resource_transform_matrix(Motion *);
extern void set_resource_translation_context(void *, s32);
extern void update_render_state_words(s32, s32, s32, s32, s32);
extern void update_render_value_pair_a(s32, s32);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void copy_global_render_float_quad(void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void func_0020F8C0(void *, const void *, const void *, s32);
extern void queue_zbuf_register_update(s32, s32);
extern void push_vu_register_state(s32);
extern void pop_vu_register_states(s32);
extern void transform_vectors_with_vu_matrix(void *);
extern void scale_active_vu_matrix_xyz_from_scalars(f32, f32, f32);
extern void process_resource_transform_object(Motion *);
extern void install_character_transform_resource_context(Motion *);
extern f32 scale_angle_by_distance(const f32 *, const f32 *, f32);

static inline void set_state(s32 mask, s32 value)
{
    update_render_state_words(mask, 0, 0, value, 0);
}

static inline void clear_state(s32 mask)
{
    update_render_state_words(0, mask, 0, 0, 0);
}

static inline void face_camera(Effect *effect)
{
    f32 position[4] __attribute__((aligned(16)));

    save_vu_matrix_and_load_optional(effect->matrix);
    vu_store_position(position);
    vu_restore_transform();
    func_0020F8C0(effect->matrix, NULL, position, 7);
}

static inline s32 get_index(Effect *effect)
{
    if (effect->track > 0 && effect->track < effect->motion->count)
        return effect->track;
    return effect->motion->matrix_index;
}

static inline void draw_outline(Effect *effect)
{
    f32 position[4] __attribute__((aligned(16)));
    Vector4 color = {0.0f, 0.0f, 0.0f, 1.0f};
    Camera *camera;

    install_character_transform_resource_context(effect->motion);
    save_vu_matrix_and_load_optional(effect->motion->matrices[get_index(effect)]);
    vu_store_position(position);
    vu_add(position, position, effect->offset);
    vu_restore_transform();
    camera = g_render_data_base->camera;
    if (camera != NULL)
        D_00427980 = scale_angle_by_distance(position, camera->position, camera->angle);
    else
        D_00427980 = D_00427980;
    copy_global_render_float_quad(&color);
}

static inline void scale_angle(Effect *effect)
{
    f32 scale[4] __attribute__((aligned(16)));

    if (effect->track >= 0 && effect->track < effect->motion->count) {
        f32 sum;
        Track *track = effect->motion->tracks[effect->track];

        vu_copy(scale, track->scale);
        sum = scale[2] + (scale[0] + scale[1]);
        if (sum != 0.0f)
            D_00427980 = 3.0f * D_00427980 / sum;
    }
}

void func_0020DC10(Effect *effect)
{
    apply_motion_object_blend(effect->motion, 0.0f, 1.0f);
    prepare_resource_transform_matrix(effect->motion);
    if (effect->textures != NULL) {
        g_mode_render_context_reset_word_00427EB8 = 0;
        set_resource_translation_context(effect->textures, effect->texture_flags);
    }
    if (effect->flags & 8) {
        set_state(0x700, 0x200);
        set_global_float_quad(effect->color[0], effect->color[1], effect->color[2], effect->alpha);
    } else {
        set_state(0x700, 0x300);
        set_global_float_quad(1.0f, 1.0f, 1.0f, effect->alpha);
    }
    if (effect->flags & 0x80)
        face_camera(effect);
    D_0044AAB8[0] = effect->unknown_2120;
    D_0044AAF8[0] = effect->unknown_2124;
    queue_zbuf_register_update(0, 0);
    push_vu_register_state(0);
    transform_vectors_with_vu_matrix(effect->matrix);
    scale_active_vu_matrix_xyz_from_scalars(effect->scale, effect->scale, effect->scale);
    if (effect->flags & 0x20) {
        set_state(0x20000000, 0x20000000);
        update_render_value_pair_a(1, 0x42);
        process_resource_transform_object(effect->motion);
        update_render_value_pair_a(1, 0x44);
        clear_state(0x20000000);
        set_global_float_quad(0.0f, 0.0f, 0.0f, 1.0f);
        set_state(0x3C00000, 0x400000);
        set_state(0x700, 0x200);
        set_state(0x10000020, 0x10000000);
        draw_outline(effect);
        set_state(0x13C00720, 0x10400200);
        if (effect->flags & 0x40)
            scale_angle(effect);
        process_resource_transform_object(effect->motion);
        set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
        clear_state(0x13C00720);
        clear_state(0x10000020);
        clear_state(0x700);
        clear_state(0x3C00000);
        set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    } else {
        process_resource_transform_object(effect->motion);
    }
    pop_vu_register_states(1);
    D_0044AAB8[0] = 0.0f;
    D_0044AAF8[0] = 0.0f;
    clear_state(0x700);
}
