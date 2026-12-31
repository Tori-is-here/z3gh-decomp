#include "m2c_prelude.h"

typedef struct Point {
    f32 x;
    f32 y;
    f32 z;
    f32 height;
} Point;

typedef struct Key {
    s16 held;
    s16 direction;
} Key;

typedef struct Actor {
    u8 unknown_0000[0x40];
    Point position;
    u8 unknown_0050[0xB20];
    s32 motion;
    u8 unknown_0B74[0x40];
    Point *ground;
    u8 unknown_0BB8[0xAC];
    s32 is_ready;
    u8 unknown_0C68[0x3C];
    f32 speed;
    f32 time;
    s16 animation;
    u8 unknown_0CAE[6];
    s16 stage;
    s16 unknown_0CB6;
    f32 frames;
    u8 unknown_0CBC[0x6E8];
    s16 target;
    u8 unknown_13A6[0x1A];
    s32 slot;
    u8 unknown_13C4[0x100];
    Key keys[0xAB];
    s32 unknown_1770;
    u8 unknown_1774[0x38];
    s32 phase;
    u8 unknown_17B0[0x98];
    f32 unknown_1848;
    u8 unknown_184C[0x1C];
    s32 transform;
    u8 unknown_186C[0x78D];
    s8 is_flying;
    u8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004;
    u8 unknown_2005;
    s8 unknown_2006;
} Actor;

extern void (*const D_0041FAD0[])(Actor *);
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern void reset_character_animation_action_state(Actor *);
extern void set_character_animation_transform(Actor *);
extern f32 measure_maximum_context_planar_distance(Actor *);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern s32 select_character_render_action_callback(Actor *);
extern s32 select_character_render_callback_from_animation_state(Actor *);
extern void record_character_animation_status_event(s32, Actor *);

static inline void set_motion(Actor *actor, s32 motion)
{
    actor->motion = motion;
    if (actor->is_flying)
        actor->motion += 0x100;
    reset_character_animation_action_state(actor);
}

static inline void set_transform(Actor *actor, s32 transform)
{
    actor->transform = transform;
    set_character_animation_transform(actor);
}

static inline void set_speed(Actor *actor, f32 speed, f32 time)
{
    actor->speed = speed;
    actor->time = time;
}

static inline void start_action(Actor *actor, s32 action)
{
    actor->unknown_2004 = 1;
    actor->unknown_1FFB = 1;
    if (action != 15)
        actor->unknown_0CB6 = 0;
    actor->unknown_2006 = 0;
    D_0041FAD0[action](actor);
    record_character_animation_status_event(1, actor);
}

void func_001BDBE0(Actor *actor)
{
    s32 action;

    advance_character_frame_state_with_unit_scale(actor, 0);
    if (actor->stage == 0 && actor->is_ready != 0) {
        set_motion(actor, 13);
        set_speed(actor, 0.1f, 0.3f);
        actor->stage = 1;
    }
    if (actor->is_flying) {
        if (actor->position.y - actor->ground->height - actor->unknown_1848 <= 0.0f) {
            actor->is_flying = 0;
            actor->motion = 13;
            reset_character_animation_action_state(actor);
            set_transform(actor, 8);
            set_speed(actor, 0.0f, 0.02f);
        }
    } else if (actor->target > -1 && measure_maximum_context_planar_distance(0) >= 15.0f &&
               actor->keys[actor->slot].held == -1 &&
               !is_phase_in_window_centered_at_180(actor->phase, 180.0f)) {
        actor->is_flying = 1;
        set_motion(actor, 13);
        set_transform(actor, 4);
        set_speed(actor, 0.0f, 0.01f);
    }
    if (actor->target > -1)
        action = select_character_render_action_callback(actor);
    else
        action = select_character_render_callback_from_animation_state(actor);
    if (actor->stage == 1 && actor->frames >= 60.0f && action == 11)
        action = 12;
    if (action >= 0 && action != actor->animation) {
        actor->unknown_1770 = 0;
        actor->stage = 0;
        if (action == 7 || action == 8)
            start_action(actor, action);
        else
            start_action(actor, 12);
    }
}
