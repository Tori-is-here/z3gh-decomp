#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct Motion {
    u8 unknown_00[0xC];
    f32 height;
} Motion;
typedef struct Fighter {
    u8 unknown_0000[0x40];
    Vector position;
    u8 unknown_0050[0xE0];
    Vector target;
    u8 unknown_0140[0xA30];
    s32 animation;
    u8 unknown_0B74[0x40];
    Motion *motion;
    u8 unknown_0BB8[0xEC];
    f32 blend;
    f32 blend_step;
    s16 action;
    s16 previous;
    s16 repeats;
    u16 flags;
    s16 stance;
    u8 unknown_0CB6[2];
    s32 unknown_0CB8;
    u8 unknown_0CBC[0x694];
    s32 side;
    u8 unknown_1354[0xC];
    u8 combo[0x4C0];
    s16 unknown_1820;
    u8 unknown_1822[0x46];
    s32 unknown_1868;
    u8 unknown_186C[0x78D];
    s8 airborne;
    u8 unknown_1FFA[3];
    s8 unknown_1FFD;
    u8 unknown_1FFE[5];
    s8 unknown_2003;
    u8 unknown_2004[0xC];
    s8 unknown_2010;
    s8 unknown_2011;
} Fighter;
extern u32 advance_pseudorandom_state(s32);
extern void reset_character_animation_action_state(Fighter *);
extern void set_character_animation_transform(Fighter *);
extern void func_001AD910(void *);
extern void func_001B25E0(s32, f32, f32);
extern void func_0022AA80(s32, s32 *);
extern void func_001DE180(Fighter *, s32);
extern void add_character_status_property_value(Fighter *, s32, s64);
extern void set_character_status_property_value_if_valid(Fighter *, s32, u16);
static inline s32 choose(s16 first)
{
    return advance_pseudorandom_state(0x20) % 5 + first;
}

static inline void choose_animation(Fighter *fighter, Vector difference)
{
    if (difference.y > 0.5f)
        fighter->animation = choose(0xB8);
    else if (difference.y < -0.5f)
        fighter->animation = choose(0xC2);
    else
        fighter->animation = advance_pseudorandom_state(0x20) % 5 + 0xBD;
}

void func_001B6C50(Fighter *fighter)
{
    s16 zero;
    fighter->previous = fighter->action;
    fighter->action = 0x26;
    if (fighter->previous == fighter->action)
        fighter->repeats++;
    else
        fighter->repeats = 0;
    switch (fighter->action) {
    case 0:
        fighter->flags = 1;
        break;

    case 1:
        fighter->flags = 2;
        break;

    case 4:
        fighter->flags = 4;
        break;

    case 5:
        fighter->flags = 8;
        break;

    case 6:
        fighter->flags = 0x10;
        break;

    case 7:
    case 8:
        fighter->flags = 0x20;
        break;

    case 9:
        fighter->flags = 0x40;
        break;

    case 11:
        fighter->flags = 0x80;
        break;

    default:
        fighter->flags = 0;
        break;
    }

    if (fighter->unknown_2010)
        fighter->flags |= 0x8000;
    zero = 0;
    if (fighter->unknown_2011 != zero)
        fighter->flags |= 0x4000;
    {
        Vector difference;
        Vector position;
        Vector *output;
        vu_copy(&position, &fighter->position);
        if (!fighter->airborne)
            position.y += fighter->motion->height;
        output = &difference;
        vu_subtract(output, &fighter->target, &position);
        switch (fighter->stance) {
        case 0:
            choose_animation(fighter, difference);
            break;

        case 1:
            fighter->animation = advance_pseudorandom_state(0x20) % 5 + 0xC7;
            break;

        case 2:
            fighter->animation = choose(0xCC);
            break;
        }

        if (fighter->airborne)
            fighter->animation += 0x100;
    }
    reset_character_animation_action_state(fighter);
    fighter->unknown_1868 = 1;
    set_character_animation_transform(fighter);
    if (fighter->previous == 0x26) {
        fighter->blend = 0.2f;
        fighter->blend_step = 0.1f;
    } else {
        fighter->blend = 1.0f;
        fighter->blend_step = 0.0f;
    }
    fighter->unknown_2003 = 1;
    fighter->unknown_0CB8 = 0;
    fighter->unknown_1FFD = 0;
    fighter->unknown_1820 = 0;
    func_001AD910(fighter->combo);
    zero = 0;
    func_001B25E0(zero, 0.8f, 0.08f);
    {
        s32 effect[4];
        effect[zero] = fighter->side;
        func_0022AA80(12, effect);
    }
    func_001DE180(fighter, zero);
    add_character_status_property_value(fighter, 8, 1);
    set_character_status_property_value_if_valid(fighter, 0x1E, zero);
}
