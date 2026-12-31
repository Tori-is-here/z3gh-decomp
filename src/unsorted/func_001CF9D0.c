#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct State {
    u8 unknown_000[0x520]; s32 action; u8 unknown_524[0xE4]; f32 unknown_608; u8 unknown_60C[0x48]; f32 blend; f32 blend_step; u8 unknown_65C[8];
    s16 mode; s16 is_looping; u8 unknown_668[0x18];
} State;
typedef struct Actor {
    u8 unknown_0000[0x40]; f32 position[4]; u8 unknown_0050[0x80]; f32 velocity[4]; u8 unknown_00E0[0x10]; f32 start[4]; f32 goal[4]; u8 unknown_0110[0x540];
    State states[2]; u8 unknown_1350[4]; struct Actor *opponent; u8 unknown_1358[0x44C]; s32 yaw; s32 pitch; u8 unknown_17AC[0x84]; f32 time; u8 unknown_1834[0x34]; s32 flags;
} Actor;
typedef struct Data { u8 unknown_0000[0x8974]; Actor *actors[4]; u8 unknown_8984[0x1C]; f32 center[4]; } Data;
typedef struct Script { u8 unknown_00[0x2C]; s32 *arguments; } Script;
extern Data *g_render_data_base;
extern f32 D_00469C90[], D_00469CA4[], D_00469CA8[], D_00469CAC[];
extern s32 D_00469CA0[];
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void set_character_animation_transform(Actor *);
extern void func_001DD8E0(Actor *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void func_0013BFB0(s32);
extern f32 query_collision_height(f32, f32, s32);
extern void dispatch_character_state_action(Actor *, s32);
static inline void rotate(void *out, void *vector)
{
    asm volatile {
        lqc2 vf1, 0(vector)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(out)
    }
}
static inline void add_to_loaded(void *out, void *vector)
{
    asm volatile {
        lqc2 vf2, 0(vector)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}
static inline Actor *get_actor(s32 number)
{
    return g_render_data_base->actors[number];
}
s32 func_001CF9D0(void *unused, Script *script)
{
    s32 *arguments = script->arguments;
    u32 flags;
    s32 action;
    State *state;
    s32 mode;
    Actor *actor;
    s32 is_second;

    action = arguments[0];
    flags = arguments[1];
    is_second = flags & 0x40;
    actor = get_actor(arguments[2]);
    state = &actor->states[0];
    if (is_second)
        state++;
    actor->flags = 0;
    if (flags & 2)
        actor->flags |= 1;
    if (flags & 4)
        actor->flags |= 2;
    if (actor->flags)
        set_character_animation_transform(actor);
    if (flags & 1) {
        state->blend = 0.01f;
        state->blend_step = 0.1f;
    } else {
        state->blend = 1.0f;
        state->blend_step = 0.0f;
        if (!is_second)
            func_001DD8E0(actor);
    }
    state->is_looping = (flags & 8) != 0;
    if (!is_second) {
        mode = 1;
        if (flags & 0x10) {
            mode = 2;
            actor->velocity[0] = 0.0f;
            actor->velocity[1] = 0.0f;
            actor->velocity[2] = D_00469CA8[0];
            actor->velocity[3] = 1.0f;
            save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
            rotate_loaded_vu_matrix_pair_about_y(actor->opponent->yaw);
            rotate(actor->velocity, actor->velocity);
            vu_restore_transform();
        }
        if (flags & 0x20) {
            f32 *goal;

            mode = 3;
            vu_copy(actor->start, actor->position);
            goal = actor->goal;
            vu_copy(actor->goal, D_00469C90);
            switch (D_00469CA0[0] & 0xF0000) {
            case 0:
                if (!(flags & 0x1000000))
                    actor->goal[1] += query_collision_height(actor->goal[0], actor->goal[2], 0);
                break;
            case 0x10000:
                vu_add(goal, goal, g_render_data_base->center);
                break;
            case 0x20000:
                save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
                rotate_loaded_vu_matrix_pair_about_y(actor->yaw);
                func_0013BFB0(actor->pitch);
                rotate(actor->goal, actor->goal);
                vu_restore_transform();
                add_to_loaded(actor->goal, actor->position);
                break;
            case 0x30000:
                save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
                rotate_loaded_vu_matrix_pair_about_y(actor->yaw);
                func_0013BFB0(actor->pitch);
                rotate(actor->goal, actor->goal);
                vu_restore_transform();
                add_to_loaded(actor->goal, actor->opponent->position);
                break;
            }
            actor->time = D_00469CA4[0];
        }
    }
    state->action = action;
    if (flags & 0x80000000)
        state->action |= 0x10000;
    state->mode = mode;
    dispatch_character_state_action(actor, flags & 0x40 ? 0x2D : 0xF);
    if (flags & 0x80)
        state->unknown_608 = D_00469CAC[0];
    return 1;
}
