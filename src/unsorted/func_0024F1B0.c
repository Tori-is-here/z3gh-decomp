#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *D_00427A64;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void scale_vector4(f32, void *, const void *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern void *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void func_0020BF40(void *, f32 *);
typedef struct Params { u8 unknown_00[0x1C]; f32 distance; u8 unknown_20[8]; f32 speed; u8 unknown_2C[4]; s16 kind; s16 unknown_32, unknown_34; s16 index; u8 unknown_38[0x20]; s16 kind2; s16 unknown_5A, unknown_5C; s16 index2; } Params;
typedef struct Effect { f32 timer; u32 flags; u8 *owner; Params *params; f32 start[4]; f32 position[4]; f32 velocity[4]; s32 goal; s32 unknown_44; void *resource; void *resource2; } Effect;
static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}
void func_0024F1B0(Effect *effect)
{
    Params *params = effect->params;
    s32 side = *(s32 *)(effect->owner + 0x1350);
    f32 offset[4];
    f32 rotation[4];
    f32 up[4];
    f32 direction[4];

    effect->goal = *(s32 *)(D_00427A64 + 0x30);
    vu_copy(effect->start, D_00427A64);
    vu_copy(effect->velocity, D_00427A64 + 0x10);
    vu_copy(effect->position, effect->start);
    scale_vector4(params->speed * frame_step(), effect->velocity, effect->velocity);
    scale_normalize_xyz_copy_and_return_length(params->distance, offset, effect->velocity);
    vu_add(effect->start, effect->start, offset);
    vu_add(effect->position, effect->position, offset);
    if (params->index)
    {
        void *root = func_0020D630(side, params->kind, params->index);
        effect->resource = create_ordered_resource_record_with_children(root, side ? 0x4000020 : 0x4000010, 0);
    }
    if (params->index2)
    {
        void *root = func_0020D630(side, params->kind2, params->index2);
        effect->resource2 = create_ordered_resource_record_with_children(root, side ? 0x4000020 : 0x4000010, 0);
    }
    up[0] = 0.0f;
    up[1] = 1.0f;
    up[2] = 0.0f;
    up[3] = 1.0f;
    normalize_xyz_copy_and_return_length(direction, effect->velocity);
    vu_negate(direction, direction);
    build_half_angle_quaternion(rotation, up, direction);
    if (effect->resource)
        func_0020BF40(effect->resource, rotation);
    if (effect->resource2)
        func_0020BF40(effect->resource2, rotation);
}
