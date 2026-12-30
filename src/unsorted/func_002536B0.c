#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 player;
} Actor;
typedef struct Parameters {
    u8 unknown_00[0x28];
    f32 speed;
    u32 bone;
    u8 unknown_30[0x28];
    s16 effect;
    u8 unknown_5A[4];
    s16 variant;
} Parameters;
typedef struct Shot {
    f32 time;
    u32 flags;
    Actor *actor;
    Parameters *parameters;
    f32 start[4];
    f32 position[4];
    f32 velocity[4];
    f32 unknown_40[4];
    s32 started;
    void *effect;
} Shot;
typedef struct Frame {
    u8 unknown_00[0x30];
    s32 count;
} Frame;
typedef struct Scene {
    u8 unknown_0000[0x8930];
    f32 time_step;
} Scene;
extern Frame *D_00427A64;
extern Scene *g_render_data_base;
extern s8 D_00428074;
extern void func_0020F730(f32 *, Actor *, u32);
extern void func_0024DEF0(f32 *, f32 *, Actor *, Parameters *, f32);
extern f32 normalize_vector3_in_place(f32 *);
extern void scale_vector4(f32 *, f32 *, f32);
extern void *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void func_0020C220(void *, f32 *, s32);

static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return g_render_data_base->time_step;
    return D_00428074 != 3 ? 1.0f : 1.2f;
}

void func_002536B0(Shot *shot)
{
    Parameters *parameters = shot->parameters;
    Actor *actor = shot->actor;
    s32 player = actor->player;
    void *root;
    u32 flags;

    shot->started = D_00427A64->count;
    func_0020F730(shot->start, shot->actor, parameters->bone);
    vu_copy(shot->position, shot->start);
    func_0024DEF0(shot->velocity, shot->start, actor, parameters, 30.0f);
    shot->velocity[1] += 0.5f;
    normalize_vector3_in_place(shot->velocity);
    scale_vector4(shot->velocity, shot->velocity, parameters->speed * frame_step());
    root = func_0020D630(player, parameters->effect, parameters->variant);
    shot->effect = create_ordered_resource_record_with_children(root, player != 0 ? 0x4000020 : 0x4000010, 0);
    func_0020C220(shot->effect, shot->position, 0);
}
