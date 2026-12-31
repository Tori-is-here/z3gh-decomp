#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct Key {
    s16 held;
    s16 direction;
} Key;

typedef struct Query {
    u8 unknown_00[0x44];
    s16 target;
    u8 unknown_46[0x12];
    s32 slot;
    u8 unknown_5C[8];
    Key keys[24];
} Query;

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
    u8 unknown_1358[8];
    Query query;
    u8 unknown_1424[0x3E4];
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
extern void func_001AD910(Query *);
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern void set_character_animation_transform(Actor *);
extern s32 select_character_render_action_callback(Actor *);
extern s32 select_character_render_callback_from_animation_state(Actor *);
extern void record_character_animation_status_event(s32, Actor *);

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

static inline s16 get_held(Query *query, s32 slot)
{
    slot <<= 2;
    query = (Query *)(slot + (s32)query);
    return query->keys[0].held;
}

static inline void set_flags(Actor *actor)
{
    if (actor->is_charged)
        actor->state_mask |= 0x8000;
    if (actor->is_guarding)
        actor->state_mask |= 0x4000;
}

static inline s32 is_landed(Actor *actor)
{
    return actor->position.y - actor->ground->w - actor->unknown_1848 <= 0.0f ? 1 : 0;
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

void func_001BF350(Actor *actor)
{
    s32 action = -1;
    f32 speed = g_render_data_base->speed * actor->rate;

    if (!(actor->state_mask & 0x40) && actor->remaining <= 10.0f) {
        set_state_mask(actor, 0);
        set_flags(actor);
    } else {
        func_001AD910(&actor->query);
    }
    advance_character_frame_state_with_unit_scale(actor, 0);
    if (actor->state_mask & 0x40) {
        if (actor->query.target > -1) {
            action = select_character_render_action_callback(actor);
            if (get_held(&actor->query, actor->query.slot) <= 0 || actor->frames >= 15.0f * speed) {
                set_state_mask(actor, 5);
                set_flags(actor);
                actor->unknown_1FFD = 1;
            }
        } else {
            action = select_character_render_callback_from_animation_state(actor);
            if (action != 2 || actor->frames >= 15.0f * speed) {
                set_state_mask(actor, 5);
                set_flags(actor);
                actor->unknown_1FFD = 1;
            }
        }
    }
    if (actor->is_ready != 0 || action == 9) {
        if (action < 0) {
            if (actor->query.target > -1)
                action = select_character_render_action_callback(actor);
            else
                action = select_character_render_callback_from_animation_state(actor);
            if (action == 9)
                action = 2;
        }
        actor->transform = 1;
        if (actor->is_flying) {
            if (is_landed(actor)) {
                actor->is_flying = 0;
                actor->transform |= 8;
            }
        }
        set_character_animation_transform(actor);
        if (action == 0)
            actor->animation = 1;
        else
            actor->animation = 0;
        start_action(actor, action);
    }
}
