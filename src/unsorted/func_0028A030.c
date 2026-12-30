#include "m2c_prelude.h"
#include "vector4.h"
typedef struct Object { u8 unknown_000[0x424]; f32 time; } Object;
typedef struct Lights { Vector4 directions[4]; Vector4 colors[4]; } Lights;
typedef struct Stage { u8 unknown_000[0xC]; u8 *textures; u8 unknown_010[0xD4]; Object *object; u8 unknown_0E8[8]; Lights lights; u8 unknown_170[0xC4]; s32 length; f32 time; } Stage;
extern f32 D_00427980;
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void write_render_scaled_basis(void *, void *, void *);
extern void update_render_context_slot(s32, s32, Vector4 *, Vector4 *);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void set_resource_translation_context(u8 *, s32);
extern void apply_render_parameter_pair_if_second_nonzero(Object *, f32, f32);
extern void prepare_resource_transform_matrix(Object *);
extern void update_render_state_words(s32, s32, s32, s32, s32);
extern void update_render_value_pair_a(s32, s64);
extern void process_resource_transform_object(Object *);
extern void copy_global_render_float_quad(Vector4 *);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void install_character_transform_resource_context(Object *);
static inline void set_lights(Lights *lights)
{
    s32 i;
    write_render_scaled_basis(lights->directions, lights->colors, &lights->colors[3]);
    for (i = 0; i < 4; i++)
        update_render_context_slot(i, 1, &lights->directions[i], &lights->colors[i]);
}
void func_0028A030(Stage *stage)
{
    push_vu_register_state(0);
    set_lights(&stage->lights);
    compose_vu_translation_from_three_axes(0.0f, 400.0f, -4000.0f);
    set_resource_translation_context(stage->textures, 0xA800);
    stage->object->time = stage->time;
    apply_render_parameter_pair_if_second_nonzero(stage->object, 0.0f, 1.0f);
    prepare_resource_transform_matrix(stage->object);
    update_render_state_words(0x20000000, 0, 0, 0x20000000, 0);
    update_render_value_pair_a(1, 0x42);
    process_resource_transform_object(stage->object);
    update_render_state_words(0, 0x20000000, 0, 0, 0);
    update_render_value_pair_a(1, 0x44);
    D_00427980 = 10.0f;
    {
        Vector4 color = {0.0f, 0.0f, 0.0f, 1.0f};
        copy_global_render_float_quad(&color);
    }
    update_render_state_words(0x13C00720, 0, 0, 0x10400200, 0);
    process_resource_transform_object(stage->object);
    set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    update_render_state_words(0, 0x13C00720, 0, 0, 0);
    install_character_transform_resource_context(stage->object);
    pop_vu_register_states(1);
    stage->time += 0.3f;
    if (stage->time >= stage->length)
        stage->time = stage->length % (s32)stage->time;
}
