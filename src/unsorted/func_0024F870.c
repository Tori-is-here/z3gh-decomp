#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Owner { f32 position[4]; f32 direction[4]; u8 unknown_20[0x10]; s32 goal; void *tasks[2][4]; s32 states[2][4]; } Owner;
extern Owner *D_00427A64;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern void func_0020F730(void *, const void *, u32);
extern void func_0024DEF0(void *, void *, u8 *, void *, f32);
extern void scale_vector4(f32, void *, const void *);
extern void retire_tcb_record(void *);
extern void func_0024E2F0(void *, s32);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern void *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void func_0020C030(void *, f32 *, s32);
extern void func_0024DD70(void *, void *, u8 *, void *, f32);
typedef struct Params { u8 unknown_00[0x28]; f32 speed; s32 joint; u8 unknown_30[0x28]; s16 kind; s16 unknown_5A, unknown_5C; s16 index; u8 unknown_60[4]; s16 kind2; s16 unknown_66, unknown_68; s16 index2; } Params;
typedef struct Effect { f32 timer; u32 flags; u8 *owner; Params *params; f32 start[4]; f32 position[4]; f32 velocity[4]; f32 rotation[4]; s32 goal; void *resource; void *resource2; f32 elapsed; } Effect;
static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}
static inline void clear_tasks(s32 side)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_00427A64->tasks[side][i])
            retire_tcb_record(D_00427A64->tasks[side][i]);
        D_00427A64->tasks[side][i] = 0;
        D_00427A64->states[side][i] = 0;
    }
}
void func_0024F870(Effect *effect)
{
    Params *params = effect->params;
    u8 *owner = effect->owner;
    s32 side = *(s32 *)(owner + 0x1350);
    f32 rotation[4];
    f32 up[4];
    f32 direction[4];
    void *root;

    effect->goal = D_00427A64->goal;
    func_0020F730(effect->start, owner, params->joint);
    vu_copy(effect->position, effect->start);
    func_0024DEF0(effect->velocity, effect->start, owner, params, 30.0f);
    scale_vector4(params->speed * frame_step(), effect->velocity, effect->velocity);
    effect->elapsed = 0.0f;
    clear_tasks(side);
    func_0024E2F0(effect, 0);
    root = func_0020D630(side, params->kind, params->index);
    effect->resource = create_ordered_resource_record_with_children(root, side ? 0x4000020 : 0x4000010, 0);
    root = func_0020D630(side, params->kind2, params->index2);
    effect->resource2 = create_ordered_resource_record_with_children(root, side ? 0x4000020 : 0x4000010, 0);
    up[0] = 0.0f;
    up[1] = 0.0f;
    up[2] = 1.0f;
    up[3] = 1.0f;
    normalize_xyz_copy_and_return_length(direction, effect->velocity);
    build_half_angle_quaternion(rotation, up, direction);
    func_0020C030(effect->resource, rotation, 0);
    func_0024DD70(effect->rotation, effect->start, owner, params, 30.0f);
}
