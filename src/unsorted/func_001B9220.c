#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct Actor Actor;

struct Actor {
    u8 unknown_0000[0x40];
    Vector position;
    u8 unknown_0050[0x80];
    Vector velocity;
    u8 unknown_00E0[0xAD4];
    Vector *ground;
    u8 unknown_0BB8[0xA0];
    f32 progress;
    s32 length;
    f32 remaining;
    s32 is_ready;
    u8 unknown_0C68[0x34];
    f32 rate;
    u8 unknown_0CA0[4];
    f32 speed;
    f32 time;
    s16 state;
    s16 previous_state;
    s16 repeats;
    u16 state_mask;
    s16 animation;
    s16 unknown_0CB6;
    f32 frames;
    u8 unknown_0CBC[0x698];
    Actor *opponent;
    u8 unknown_1358[0x4C];
    s16 target;
    u8 unknown_13A6[0x462];
    f32 hold_time;
    f32 unknown_180C;
    f32 total_time;
    u8 unknown_1814[0x34];
    f32 unknown_1848;
    u8 unknown_184C[0x1C];
    s32 transform;
    u8 unknown_186C[0x78D];
    s8 is_flying;
    u8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC;
    s8 unknown_1FFD;
    u8 unknown_1FFE[6];
    s8 unknown_2004;
    u8 unknown_2005;
    s8 unknown_2006;
    u8 unknown_2007[9];
    s8 is_charged;
    s8 is_guarding;
};

typedef struct RenderData {
    u8 unknown_0000[0x8930];
    f32 speed;
} RenderData;

extern RenderData *g_render_data_base;
extern void (*const D_0041FAD0[])(Actor *);
extern f32 sinf(f32);
extern void scale_vector4(f32, Vector *, Vector *);
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern void set_character_animation_transform(Actor *);
extern s32 select_character_render_action_callback(Actor *);
extern s32 select_character_render_callback_from_animation_state(Actor *);
extern void record_character_animation_status_event(s32, Actor *);

static inline f32 maximum(f32 a, f32 b)
{
    /* Written out this way, the original's branches come out. */
    if (a > b)
        a = a;
    else
        a = b;
    return a;
}

static inline f32 get_ratio(f32 frames, f32 total)
{
    return 1.0f - frames / total;
}

static inline void move(Actor *actor)
{
    Vector offset;
    f32 speed = g_render_data_base->speed * actor->rate;
    f32 ratio = maximum(0.0f, get_ratio(actor->frames, actor->total_time));

    if (ratio > 0.0f) {
        ratio = sinf(1.5707964f * ratio);
        ratio = ratio * ratio;
    }
    scale_vector4(ratio * speed, &offset, &actor->velocity);
    vu_add(&actor->position, &actor->position, &offset);
}

static inline void update_progress(Actor *actor)
{
    switch (actor->animation) {
    case 1:
        actor->progress = actor->length * (actor->frames / actor->total_time);
        break;
    default:
        if (actor->frames < 10.0f)
            actor->progress = 10.0f * sinf(1.5707964f * (actor->frames / 10.0f));
        break;
    }
}

static inline void set_state_mask(Actor *actor, s32 state)
{
    if (state == -1)
        state = actor->state;
    switch (state) {
    case 0:
        actor->state_mask = 1;
        break;
    case 1:
        actor->state_mask = 2;
        break;
    case 4:
        actor->state_mask = 4;
        break;
    case 5:
        actor->state_mask = 8;
        break;
    case 6:
        actor->state_mask = 0x10;
        break;
    case 7:
    case 8:
        actor->state_mask = 0x20;
        break;
    case 9:
        actor->state_mask = 0x40;
        break;
    case 11:
        actor->state_mask = 0x80;
        break;
    default:
        actor->state_mask = 0;
        break;
    }
}

static inline void allow_actions(Actor *actor)
{
    if (actor->is_charged)
        actor->state_mask |= 0x8000;
    if (actor->is_guarding)
        actor->state_mask |= 0x4000;
    if (actor->progress >= 15.0f)
        actor->unknown_1FFD = 0;
}

static inline s32 is_landed(Actor *actor)
{
    return actor->position.y - actor->ground->w - actor->unknown_1848 <= 0.0f;
}

static inline s32 select_action(Actor *actor)
{
    s32 action;

    if (actor->target > -1)
        action = select_character_render_action_callback(actor);
    else
        action = select_character_render_callback_from_animation_state(actor);
    return action;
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

void func_001B9220(Actor *actor)
{
    s32 action;

    move(actor);
    advance_character_frame_state_with_unit_scale(actor, 0);
    update_progress(actor);
    actor->remaining = actor->length - actor->progress;
    if (actor->remaining <= 15.0f ||
        (actor->opponent->remaining < actor->remaining && actor->opponent->remaining <= 8.0f)) {
        set_state_mask(actor, 0);
        allow_actions(actor);
    }
    if (actor->is_ready != 0 || actor->frames >= actor->hold_time) {
        actor->transform = 1;
        if (actor->is_flying) {
            if (is_landed(actor)) {
                actor->is_flying = 0;
                actor->transform |= 8;
                actor->speed = 0.0f;
                actor->time = 0.1f;
            }
        }
        action = select_action(actor);
        set_character_animation_transform(actor);
        if (action == 0)
            actor->animation = 1;
        else
            actor->animation = 0;
        start_action(actor, action);
        actor->unknown_180C = 30.0f;
    }
}
