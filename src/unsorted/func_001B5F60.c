#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Actor {
    u8 unknown_0000[0x40];
    f32 velocity[4];
    u8 unknown_0050[0xB0];
    f32 previous_velocity[4];
    u8 unknown_0110[0xA60];
    s32 motion;
    u8 unknown_0B74[0x130];
    f32 speed;
    f32 time;
    s16 state;
    s16 previous_state;
    s16 repeats;
    u16 state_mask;
    s16 animation;
    u8 unknown_0CB6[2];
    f32 blend;
    u8 unknown_0CBC;
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x692];
    s32 player;
    u8 unknown_1354[0xC];
    u8 query[0x30];
    f32 position;
    u8 unknown_1394[4];
    f32 target;
    u8 unknown_139C[0x484];
    s16 unknown_1820;
    u8 unknown_1822[0x7D7];
    s8 unknown_1FF9;
    u8 unknown_1FFA[3];
    s8 unknown_1FFD;
    u8 unknown_1FFE[5];
    s8 unknown_2003;
    s8 unknown_2004;
    u8 unknown_2005[0xB];
    s8 is_charged;
    s8 is_guarding;
} Actor;
typedef struct Event {
    s32 unknown_00[3];
    s32 kind;
    s32 player;
    s32 unknown_14[6];
} Event;
extern void func_0021A570(s32, Event *);
extern u32 advance_pseudorandom_state(s32);
extern void reset_character_animation_action_state(Actor *);
extern void reset_character_animation_request_state(Actor *);
extern void release_character_animation_rpc_state_if_active(Actor *);
extern void func_001AD910(void *);
extern void add_character_status_property_value(Actor *, s32, s32);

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

void func_001B5F60(Actor *actor)
{
    Event event;

    actor->previous_state = actor->state;
    actor->state = 40;
    if (actor->previous_state == actor->state)
        actor->repeats++;
    else
        actor->repeats = 0;
    set_state_mask(actor, -1);
    if (actor->is_charged)
        actor->state_mask |= 0x8000;
    if (actor->is_guarding)
        actor->state_mask |= 0x4000;
    event.player = actor->player;
    event.kind = 0;
    func_0021A570(13, &event);
    actor->motion = 0x100;
    switch (actor->animation) {
    case 2:
        actor->animation = 244;
        break;
    case 3:
        actor->animation = 246;
        break;
    default:
        actor->animation = actor->position - actor->target > 0.0f ? 248 : 250;
        break;
    }
    actor->animation += advance_pseudorandom_state(32) / 10 & 1;
    reset_character_animation_action_state(actor);
    actor->unknown_1FF9 = 1;
    vu_copy(actor->velocity, actor->previous_velocity);
    actor->speed = 1.0f;
    actor->time = 0.0f;
    actor->blend = 0.0f;
    actor->unknown_2003 = 0;
    actor->unknown_1FFD = 0;
    actor->unknown_1820 = 0;
    actor->unknown_0CBD = 1;
    actor->unknown_2004 = 0;
    reset_character_animation_request_state(actor);
    release_character_animation_rpc_state_if_active(actor);
    func_001AD910(actor->query);
    add_character_status_property_value(actor, 12, 1);
}
