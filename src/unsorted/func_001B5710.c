#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0xB70];
    s32 motion;
    u8 unknown_0B74[0x30];
    s32 character;
    u8 unknown_0BA8[0xF8];
    f32 unknown_0CA0;
    f32 speed;
    f32 time;
    s16 state;
    s16 previous_state;
    s16 repeats;
    u16 state_mask;
    s16 animation;
    u8 unknown_0CB6[2];
    f32 blend;
    u8 unknown_0CBC[0x6A4];
    u8 query[0x488];
    f32 distance;
    f32 full_distance;
    u8 unknown_17F0[0x30];
    s16 unknown_1820;
    u8 unknown_1822[0x8A];
    f32 frames;
    u8 unknown_18B0[0x749];
    s8 unknown_1FF9;
    u8 unknown_1FFA[3];
    s8 unknown_1FFD;
    u8 unknown_1FFE[5];
    s8 unknown_2003;
    u8 unknown_2004[0xB];
    s8 unknown_200F;
    s8 is_charged;
    s8 is_guarding;
} Actor;

extern void reset_character_animation_action_state(Actor *);
extern s32 lookup_character_animation_transition_rule(Actor *, s32);
extern void reset_character_animation_event_state(Actor *, s32);
extern void update_character_meta_control_target(Actor *);
extern void set_character_animation_state_mode(Actor *, s32);
extern void func_001AD910(void *);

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

void func_001B5710(Actor *actor)
{
    actor->previous_state = actor->state;
    actor->state = 43;
    if (actor->previous_state == actor->state)
        actor->repeats++;
    else
        actor->repeats = 0;
    set_state_mask(actor, -1);
    if (actor->is_charged)
        actor->state_mask |= 0x8000;
    if (actor->is_guarding)
        actor->state_mask |= 0x4000;
    actor->motion = 58;
    if (actor->unknown_1FF9)
        actor->motion += 0x100;
    reset_character_animation_action_state(actor);
    actor->speed = 0.0f;
    actor->time = 0.1f;
    actor->blend = 0.0f;
    actor->unknown_2003 = 1;
    actor->unknown_1FFD = 1;
    actor->unknown_1820 = 0;
    actor->unknown_0CA0 = 0.0f;
    actor->animation = 0;
    actor->frames = 120.0f + 120.0f * (actor->distance / actor->full_distance);
    if (actor->is_charged)
        actor->frames += 60.0f;
    if (lookup_character_animation_transition_rule(actor, actor->character))
        actor->frames += 60.0f;
    reset_character_animation_event_state(actor, 0);
    if ((s32)actor->unknown_200F >= 1)
        actor->unknown_200F = 2;
    update_character_meta_control_target(actor);
    set_character_animation_state_mode(actor, 3);
    func_001AD910(actor->query);
}
