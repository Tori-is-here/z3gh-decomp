#include "m2c_prelude.h"

typedef struct Slot {
    u8 unknown_00[0x30];
} Slot;

typedef struct Blend {
    Slot slots[8];
    Slot *slot_pointers[8];
    s32 unknown_1A0;
    u8 unknown_1A4[4];
    s8 unknown_1A8;
    s8 unknown_1A9;
    s8 unknown_1AA;
    s8 unknown_1AB;
    s8 unknown_1AC;
    s8 unknown_1AD;
    s8 kept_1AE;
    s8 kept_1AF;
    s8 kept_1B0;
    u8 unknown_1B1[3];
    f32 weight;
    f32 time;
    f32 limit;
    u8 unknown_1C0[4];
    s16 unknown_1C4;
} Blend;

typedef struct Actor {
    u8 unknown_000[0x920];
    Blend blend;
    u8 unknown_AE8[0x7C];
    s32 unknown_B64;
    u8 unknown_B68[0x144];
    s16 action;
    s16 previous_action;
    s16 repeat_count;
    u16 route_mask;
    s16 unknown_CB4;
    u8 unknown_CB6[2];
    s32 unknown_CB8;
    u8 unknown_CBC[0x6A4];
    u8 effects[0x4C0];
    s16 unknown_1820;
    u8 unknown_1822[0x20E];
    s16 unknown_1A30[7];
    u8 unknown_1A3E[0x5BF];
    s8 unknown_1FFD;
    s8 unknown_1FFE;
    u8 unknown_1FFF[4];
    s8 unknown_2003;
    u8 unknown_2004[0xC];
    s8 is_marked_8000;
    s8 is_marked_4000;
} Actor;

extern void cancel_character_animation_transition(Actor *);
extern void func_001AD910(void *);
extern void release_character_animation_rpc_state_if_active(Actor *);
extern void reset_character_animation_request_state(Actor *);

static inline void begin_action(Actor *actor, s32 action)
{
    actor->previous_action = actor->action;
    actor->action = action;
    if (actor->previous_action == actor->action)
        actor->repeat_count++;
    else
        actor->repeat_count = 0;
}

static inline void update_route_mask(Actor *actor, s32 action)
{
    if (action == -1)
        action = actor->action;
    switch (action) {
    case 0:
        actor->route_mask = 1;
        break;
    case 1:
        actor->route_mask = 2;
        break;
    case 4:
        actor->route_mask = 4;
        break;
    case 5:
        actor->route_mask = 8;
        break;
    case 6:
        actor->route_mask = 0x10;
        break;
    case 7:
    case 8:
        actor->route_mask = 0x20;
        break;
    case 9:
        actor->route_mask = 0x40;
        break;
    case 11:
        actor->route_mask = 0x80;
        break;
    default:
        actor->route_mask = 0;
        break;
    }
}

static inline void reset_blend(Blend *blend)
{
    s32 i;
    blend->unknown_1C4 = 0;
    blend->weight = 1.0f;
    blend->time = 0.0f;
    blend->limit = -1.0f;
    for (i = 0; i < 8; i++)
        blend->slot_pointers[i] = &blend->slots[i];
    blend->unknown_1A8 = 0;
    blend->unknown_1A0 = 0;
    blend->unknown_1A9 = 0;
    blend->unknown_1AA = 0;
    blend->unknown_1AB = 0;
    blend->unknown_1AC = 0;
    blend->unknown_1AD = 0;
    blend->kept_1AE = 0;
    blend->kept_1AF = 0;
    blend->kept_1B0 = 0;
}

/* Starts action 27 of a fighter and resets its animation, but keeps three values of the blend. */
void func_001B8FA0(Actor *actor)
{
    begin_action(actor, 27);
    update_route_mask(actor, -1);
    if (actor->is_marked_8000 != 0)
        actor->route_mask |= 0x8000;
    if (actor->is_marked_4000 != 0)
        actor->route_mask |= 0x4000;
    func_001AD910(actor->effects);
    {
        Blend *blend = &actor->blend;
        s8 kept_1B0 = blend->kept_1B0;
        s8 kept_1AE = blend->kept_1AE;
        s8 kept_1AF = blend->kept_1AF;
        reset_blend(blend);
        blend->kept_1B0 = kept_1B0;
        blend->kept_1AE = kept_1AE;
        blend->kept_1AF = kept_1AF;
        blend->limit = 10000.0f;
    }
    actor->unknown_B64 = 0;
    reset_character_animation_request_state(actor);
    release_character_animation_rpc_state_if_active(actor);
    actor->unknown_CB8 = 0;
    actor->unknown_2003 = 0;
    actor->unknown_1FFD = 0;
    actor->unknown_1820 = 0;
    actor->unknown_1FFE = 1;
    actor->unknown_CB4 = 0;
    actor->unknown_1A30[0] = 0;
    actor->unknown_1A30[1] = 0;
    actor->unknown_1A30[2] = 0;
    actor->unknown_1A30[3] = 0;
    actor->unknown_1A30[4] = 0;
    actor->unknown_1A30[5] = 0;
    actor->unknown_1A30[6] = -1;
    cancel_character_animation_transition(actor);
}
