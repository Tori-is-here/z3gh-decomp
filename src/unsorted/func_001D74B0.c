#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

typedef struct Actor {
    u8 unknown_0000[0x130];
    Vector4 hit_position;
    u8 unknown_0140[0x1EF0];
} Actor;

typedef struct Shot {
    u8 unknown_00[0x10];
    Vector4 velocity;
    u8 unknown_20[0x20];
    s32 unknown_40;
    s32 unknown_44;
    s16 unknown_48;
    u8 unknown_4A[4];
    s8 side;
    s8 target;
} Shot;

typedef struct Request {
    void *position;
    Vector4 *direction;
    Actor *actor;
    u8 unknown_0C[0x14];
} Request;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Actor actors[4];
} RenderData;

extern RenderData *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern f32 normalize_xyz_copy_and_return_length(void *, void *);
extern s32 func_001DC040(Actor *);
extern void func_0021D270(s32, Request *);
extern void func_001EA470(s32, s32, u32, s32 *, f32, f32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void func_0013C030(f32);
extern void func_001DB280(Actor *, s32, s32, s32, Shot *, Vector4 *);
extern void apply_character_shot_animation_adjustment(Actor *, s32);
extern void func_0024B3B0(Actor *);

static inline Actor *get_actor(s32 side)
{
    return &g_render_data_base->actors[side];
}

static inline void start_effect(Request *request, s32 kind, void *position, Vector4 *direction, s32 side)
{
    request->position = position;
    request->direction = direction;
    request->actor = get_actor(side);
    func_0021D270(kind, request);
}

static inline void stop(Shot *shot)
{
    shot->unknown_48 = 0;
    shot->unknown_40 = 0;
}

s32 func_001D74B0(void *data, s32 event)
{
    s32 result = 1;
    Shot *shot = data;
    s32 target = shot->target;
    Actor *actor = get_actor(1 - shot->side);
    Request request;
    Vector4 direction;
    Vector4 bounce;

    normalize_xyz_copy_and_return_length(&direction, &shot->velocity);
    switch (event) {
    case 0:
        result = func_001DC040(actor);
        stop(shot);
        switch (result) {
        case 2:
            start_effect(&request, 2, &actor->hit_position, &direction, target);
            break;
        case 3:
        case 4:
            func_001EA470(1, 0x19, 0, 0, 0.0f, 1.0f);
            push_vu_register_state(g_mode_vu_render_state_context_003A7000);
            func_0013C030(0.7853982f);
            vu_transform_direction(&bounce, &shot->velocity);
            if (bounce.y < 0.0f)
                bounce.y = -bounce.y;
            bounce.y += 1.9f;
            pop_vu_register_states(1);
            func_001DB280(actor, 1, 2, -(shot->target + 1), shot, &bounce);
            start_effect(&request, 3, &actor->hit_position, &direction, target);
            if (result == 3)
                apply_character_shot_animation_adjustment(actor, 3);
            break;
        case 5:
        case 6:
            func_001EA470(1, 0x1A, 0, 0, 0.0f, 1.0f);
            func_001DB280(actor, 1, 3, -(shot->target + 1), shot, 0);
            start_effect(&request, 4, &actor->hit_position, &direction, target);
            apply_character_shot_animation_adjustment(actor, 5);
            break;
        }
        break;
    case 1:
        if (shot->side == 0)
            func_001EA470(result, 0x1D, 0, 0, 0.0f, 1.0f);
        start_effect(&request, 2, shot, &direction, target);
        stop(shot);
        break;
    case 2:
        result = 0;
        break;
    case 3:
        func_001EA470(result, 0x1D, 0, 0, 0.0f, 1.0f);
        start_effect(&request, 2, shot, &direction, target);
        stop(shot);
        break;
    case 4:
        func_001EA470(result, 0x1E, 0, 0, 0.0f, 1.0f);
        start_effect(&request, 6, shot, &direction, target);
        stop(shot);
        break;
    case 6:
        func_0024B3B0(actor);
        stop(shot);
        break;
    }
    return result;
}
