#include "m2c_prelude.h"

// 3.0.1b95|-O4,p|prepare_character_render_contexts
#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct TransformInput {
    f32 position[4];
    f32 scale;
    f32 scale_squared;
} TransformInput;

typedef struct Character {
    f32 position[4];
    u8 unknown_010[0x51C];
    void *resources;
    u8 unknown_530[0x40];
    f32 matrix[4][4];
    f32 basis[3][4];
    f32 unknown_5E0[4];
    u16 light_index;
    u8 unknown_5F2[6];
    s64 control;
    f32 unknown_600;
    u8 unknown_604[0x48];
    f32 scale;
    u8 unknown_650[0x1C];
    s8 is_hidden;
    s8 is_disabled;
    u8 unknown_66E[0x12];
} Character;

typedef struct Actor {
    u8 unknown_0000[0x650];
    Character characters[2];
    s32 index;
    u8 unknown_1354[0x4F4];
    f32 unknown_1848;
    u8 unknown_184C[0x28];
    f32 fade;
    u8 unknown_1878[4];
    u8 color[3];
    u8 unknown_187F;
    u8 other_color[3];
    u8 unknown_1883[0x78D];
    s8 is_tinted;
} Actor;

typedef struct Camera {
    f32 position[4];
    u8 unknown_10[0x24];
    f32 angle;
} Camera;

typedef struct Scene {
    u8 unknown_0000[0x264];
    Camera *camera;
    u8 unknown_0268[0x86C4];
    s32 is_paused;
    f32 brightness;
    u8 unknown_8934[0x34];
    u8 flash_color[4];
    f32 flash;
    u8 unknown_8970[0x183];
    s8 flash_target;
} Scene;

extern Scene *g_render_data_base;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_00427980;
extern f32 D_00428158;
extern void func_001E13A0(Actor *);
extern void push_vu_register_state(Actor *);
extern void pop_vu_register_states(s32);
extern void build_transform_scene_matrix_vectors(void *, void *, s32);
extern void set_render_context_mode(s32);
extern void write_render_scaled_basis(void *, void *, void *);
extern void update_render_context_slot(s32, s32, void *, void *);
extern void set_render_scalar_value(f32);
extern void set_shared_render_aux_scalar(f32);
extern void set_shared_render_control_value(s64);
extern void set_weighted_vec4_state(void *);
extern void mask_and_set_render_feature_flags(s32, s32);
extern void set_render_float_quad_source(void *);
extern f32 scale_angle_by_distance(const f32 *, const f32 *, f32);
extern void prepare_and_draw_character_components(void *, s32);
extern void update_character_render_slot_passes(Actor *);

static inline void vu_approach(void *target, void *vector, f32 ratio)
{
    u32 bits;
    asm volatile {
        lqc2 vf1, 0(vector)
        lqc2 vf2, 0(target)
        mfc1 bits, ratio
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0x
        vmaddx.xyz vf1, vf2, vf3x
        sqc2 vf1, 0(vector)
    }
}

static inline void set_color(Vector4 *color, u8 *bytes)
{
    color->color.r = (s32)bytes[0] / 255.0f;
    color->color.g = (s32)bytes[1] / 255.0f;
    color->color.b = (s32)bytes[2] / 255.0f;
}

static inline void set_scale(f32 scale, TransformInput *input)
{
    input->scale = scale;
    input->scale_squared = input->scale * input->scale;
}

static inline void set_context(Character *character)
{
    s32 i;
    f32 *row;

    write_render_scaled_basis(character->matrix, character->basis, character->unknown_5E0);
    for (i = 0, row = character->matrix[0]; i < 4; i++, row += 4)
        update_render_context_slot(i, 1, row, row + 16);
}

static inline s32 is_below(s32 index, s32 count)
{
    return index < count;
}

void prepare_character_render_contexts(Actor *actor)
{
    s32 i;
    Scene *scene = g_render_data_base;
    f32 *fade;
    Vector4 color;
    f32 blend;
    Vector4 other_color;
    Vector4 flash_color;
    Character *character;
    s32 count;
    TransformInput input;
    s32 j;

    count = 0;
    character = NULL;
    i = 0;
    while (i < 2) {
        if (actor->characters[i].is_hidden == 0 && actor->characters[i].is_disabled == 0) {
            if (character == NULL)
                character = &actor->characters[i];
            count++;
        }
        i++;
    }

    if (character != NULL) {
        if (scene->is_paused == 0)
            func_001E13A0(actor);
        fade = &actor->fade;
        set_color(&color, actor->color);
        set_color(&other_color, actor->other_color);
        blend = 0.0f;
        if (scene->flash > 0.0f && (scene->flash_target == actor->index || scene->flash_target == 4)) {
            f32 ratio;

            set_color(&flash_color, scene->flash_color);
            ratio = scene->flash * (1.0f - 0.24705881f * *fade);
            vu_approach(&flash_color, &color, ratio);
            vu_approach(&flash_color, &other_color, ratio);
            blend = scene->flash;
        }
        blend = blend > *fade * *fade ? blend : *fade * *fade;
        push_vu_register_state(actor);
        for (j = 0; is_below(j, count); j++, character++) {
            set_scale(2.0f, &input);
            vu_copy(input.position, character->position);
            build_transform_scene_matrix_vectors(character->matrix, &input, character->light_index);
            set_render_context_mode(1);
            set_context(character);
            g_mode_render_context_reset_word_00427EB8 = 0;
            set_render_scalar_value(character->scale * scene->brightness);
            set_shared_render_aux_scalar(0.01f + actor->unknown_1848);
            set_shared_render_control_value(character->control);
            {
                Vector4 tint = {0.0f, 0.0f, 0.0f, 1.0f};
                f32 weight = blend;
                if (actor->is_tinted) {
                    tint.color.r = 200.0f / 255.0f;
                    tint.color.g = 100.0f / 255.0f;
                    tint.color.b = 100.0f / 255.0f;
                    weight = 1.0f;
                }
                if (blend > 0.0f) {
                    color.color.a = blend;
                    set_weighted_vec4_state(&color);
                    mask_and_set_render_feature_flags(-1, 2);
                }
                vu_approach(&other_color, &tint, weight);
                set_render_float_quad_source(&tint);
            }
            if (scene->camera != NULL ? 1 : 0)
                D_00427980 =
                    scale_angle_by_distance(input.position, scene->camera->position, scene->camera->angle);
            else
                D_00427980 = D_00427980;
            D_00428158 = character->unknown_600;
            prepare_and_draw_character_components(character->resources, 0);
            D_00428158 = 0.0f;
            mask_and_set_render_feature_flags(-3, 0);
        }

        pop_vu_register_states(1);
        update_character_render_slot_passes(actor);
    }
}
