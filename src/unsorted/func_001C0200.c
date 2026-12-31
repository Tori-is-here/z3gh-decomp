#include "m2c_prelude.h"

typedef struct Ground {
    u8 unknown_00[0xC];
    f32 height;
} Ground;

typedef struct Actor {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0x10];
    f32 center[4];
    u8 unknown_0070[0xB00];
    s32 motion;
    u8 unknown_0B74[0x40];
    Ground *ground;
    u8 unknown_0BB8[0xEC];
    f32 speed;
    f32 blend;
    s16 state;
    u8 unknown_0CAE[6];
    s16 animation;
    s16 step;
    u8 unknown_0CB8[0x69C];
    struct Actor *partner;
    u8 unknown_1358[0x4C];
    s16 action;
    u8 unknown_13A6[0x406];
    s32 phase;
    u8 unknown_17B0[0x98];
    f32 ground_offset;
    u8 unknown_184C[0x1C];
    s32 transform;
    u8 unknown_186C[0x78D];
    s8 is_flying;
    u8 unknown_1FFA[1];
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004;
    u8 unknown_2005[1];
    s8 unknown_2006;
} Actor;

extern void (*const D_0041FAD0[])(Actor *);
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern void record_character_animation_status_event(s32, Actor *);
extern void reset_character_animation_action_state(Actor *);
extern s32 select_character_render_action_callback(Actor *);
extern s32 select_character_render_callback_from_animation_state(Actor *);
extern void set_character_animation_transform(Actor *);

static inline s32 is_on_ground(Actor *actor)
{
    return actor->position[1] - actor->ground->height - actor->ground_offset <= 0.0f;
}

void func_001C0200(Actor *actor)
{
    s32 state;

    advance_character_frame_state_with_unit_scale(actor, 0);
    if (actor->is_flying) {
        if (is_on_ground(actor)) {
            actor->motion = 3;
            actor->is_flying = 0;
            reset_character_animation_action_state(actor);
            actor->transform = 8;
            set_character_animation_transform(actor);
            actor->speed = 0.0f;
            actor->blend = 0.02f;
        }
    } else if (actor->partner->is_flying && !is_on_ground(actor->partner) &&
               !is_phase_in_window_centered_at_180(actor->phase, 180.0f)) {
        Actor *partner = actor->partner;
        f32 x;
        f32 y;
        f32 z;

        x = actor->center[0] - partner->center[0];
        x *= x;
        y = actor->center[1] - partner->center[1];
        y *= y;
        z = actor->center[2] - partner->center[2];
        z *= z;
        if (!(y <= 4.0f) && (x + z) / y < 5.0f) {
            actor->is_flying = 1;
            actor->motion = 3;
            if (actor->is_flying)
                actor->motion += 0x100;
            reset_character_animation_action_state(actor);
            actor->transform = 4;
            set_character_animation_transform(actor);
            actor->speed = 0.0f;
            actor->blend = 0.01f;
        }
    }
    state = actor->action > -1 ? select_character_render_action_callback(actor)
                               : select_character_render_callback_from_animation_state(actor);
    if (state >= 0 && state != actor->state) {
        actor->unknown_2004 = 1;
        actor->unknown_1FFB = 1;
        actor->animation = 0;
        if (state != 15)
            actor->step = 0;
        actor->unknown_2006 = 0;
        D_0041FAD0[state](actor);
        record_character_animation_status_event(1, actor);
    }
}
