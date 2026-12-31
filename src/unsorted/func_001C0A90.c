#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Attack {
    s16 unknown_00;
    u16 reaction;
    s16 kind;
    s16 level;
    u8 unknown_08[8];
} Attack;

typedef struct Actor Actor;

struct Actor {
    u8 unknown_0000[0xD0];
    Vector direction;
    u8 unknown_00E0[0x50];
    Vector center;
    u8 unknown_0140[0x510];
    Vector position;
    u8 unknown_0660[0xCF4];
    Actor *opponent;
    u8 unknown_1358[0x4A0];
    Attack *attacks;
};

typedef struct Burst {
    Vector *position;
    Vector *direction;
    s32 speed;
    s32 unknown_0C[9];
} Burst;

typedef struct Event {
    Actor *actor;
    s32 kind;
} Event;

typedef struct Shake {
    f32 unknown_00, unknown_04, unknown_08, unknown_0C, unknown_10, unknown_14;
} Shake;

extern u32 advance_pseudorandom_state(s32);
extern void dispatch_character_animation_action(Actor *, s32);
extern void func_001AA3A0(s32, Shake *);
extern void func_001B25E0(s32, f32, f32);
extern void func_001EA470(s32, s32, s32, s32, f32, f32);
extern void func_0021A570(s32, Burst *);
extern void func_0024B710(s32, Event);
extern void normalize_vector3_in_place(Vector *);

static inline f32 get_random_angle(void)
{
    return 3.14159265358979323846 * (f32)advance_pseudorandom_state(32) / 4294967294.0;
}

/* Plays the effects and the reaction of a hit. */
void func_001C0A90(Actor *actor, s32 attack, s32 is_strong, f32 speed)
{
    Event change;
    Burst burst;
    Shake shake;
    Vector direction;
    Attack *attacks;
    s32 kind;
    Attack *current;
    s32 sound;
    s32 reaction;
    s32 effect;
    s32 event;
    s32 is_random;

    is_random = 1;
    attacks = actor->attacks;
    current = &attacks[attack];
    kind = attacks[0].kind;
    sound = current->reaction / 1000;
    event = -1;
    reaction = current->reaction - sound * 1000;
    if (sound >= 32 && sound < 48) {
        event = sound - 32;
        sound = 0;
    }
    switch (current->kind) {
    case 0:
        if (reaction == 200)
            reaction = 103;
        if (sound == 0) {
            switch (attack) {
            case 5:
                effect = 5;
                sound = 16;
                vu_subtract(&direction, &actor->position, &actor->opponent->position);
                is_random = 0;
                break;
            case 1:
                sound = 2;
                effect = 0;
                break;
            default:
                sound = 2;
                effect = 0;
                break;
            }
        }
        break;
    case 1:
        if (reaction == 200)
            reaction = 107;
        if (sound == 0) {
            switch (attack) {
            case 2:
                if (kind == 1)
                    sound = 11;
                else
                    sound = 2;
                break;
            case 1:
                sound = 11;
                break;
            default:
                sound = 11;
                break;
            }
        }
        effect = 1;
        break;
    case 2:
        if (reaction == 200)
            reaction = 102;
        if (sound == 0) {
            switch (attack) {
            case 1:
                sound = 59;
                break;
            default:
                sound = 59;
                break;
            }
        }
        effect = 2;
        vu_copy(&direction, &actor->direction);
        is_random = 0;
        func_001B25E0(0, 0.5f, 0.1f);
        break;
    case 4:
        if (reaction == 200)
            reaction = 400;
        if (sound == 0) {
            if (attacks[5].level == 12) {
                sound = 15;
            } else {
                switch (kind) {
                case 1:
                    sound = 5;
                    break;
                case 2:
                    sound = 14;
                    break;
                case 3:
                    sound = 13;
                    break;
                default:
                    sound = 5;
                    break;
                }
            }
        }
        effect = 3;
        vu_subtract(&direction, &actor->position, &actor->opponent->position);
        is_random = 0;
        break;
    case 3:
        if (reaction == 200)
            reaction = 102;
        if (sound == 0)
            sound = 59;
        effect = 2;
        break;
    }
    if (event < 0) {
        if (is_random) {
            direction.x = get_random_angle();
            direction.y = get_random_angle();
            direction.z = get_random_angle();
            direction.w = 1.0f;
        }
        normalize_vector3_in_place(&direction);
        burst.position = &actor->center;
        burst.direction = &direction;
        burst.speed = speed;
        if (is_strong) {
            switch (effect) {
            case 0:
            case 1:
                effect = 10;
                break;
            case 2:
                effect = 11;
                break;
            }
        }
        func_0021A570(effect, &burst);
        func_001EA470(1, sound, 0, 0, 0.0f, 1.0f);
    } else {
        change.actor = actor;
        change.kind = 1;
        func_0024B710(event, change);
    }
    shake.unknown_00 = 0.0f;
    shake.unknown_04 = 1.2f;
    shake.unknown_08 = 0.0f;
    shake.unknown_0C = 1.0f;
    shake.unknown_14 = 0.6f;
    shake.unknown_10 = 0.4f;
    if (is_strong) {
        shake.unknown_10 = 0.6f;
        shake.unknown_04 = 1.8f;
        shake.unknown_14 = 0.8f;
    }
    func_001AA3A0(2, &shake);
    dispatch_character_animation_action(actor, reaction);
}
