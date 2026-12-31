#include "m2c_prelude.h"

typedef struct Action {
    u8 unknown_00[9];
    s8 cost;
    u8 unknown_0A[10];
} Action;

typedef struct Actions {
    u8 unknown_00[0xD4];
    Action entries[1];
} Actions;
typedef struct Character Character;

struct Character {
    u8 unknown_0000[0xBA4];
    s32 level;
    u8 unknown_0BA8[8];
    s16 *selectors;
    u8 unknown_0BB4[0x7A0];
    Character *opponent;
    u8 unknown_1358[0x47C];
    f32 energy;
    f32 energy_base;
    u8 unknown_17DC[8];
    f32 energy_reserve;
    u8 unknown_17E8[0x70];
    f32 full_time;
    u8 unknown_185C[0x1C4];
    f32 cost_scale;
    u8 unknown_1A24[0x1C];
    f32 boost_time;
    u8 unknown_1A44[0x2B4];
    Actions *actions;
    u8 unknown_1CFC[0x2D9];
    s8 double_cost;
    s8 half_cost;
    s8 limited;
    u8 unknown_1FD8[0x20];
    s8 action;
    u8 unknown_1FF9[0x11];
    s8 free_actions;
    u8 unknown_200B[5];
    s8 uses_reserve;
};

extern s32 count_character_animation_selector_matches(s32, s32);

static inline f32 get_limit(Character *character)
{
    if (character->selectors[0] != 0 && count_character_animation_selector_matches(0, 27) > 0)
        return 0.0f;
    return character->actions->entries[character->level].cost * 1000;
}

/* Takes energy from a character (or gives it back for a negative amount).
 * Returns 0 when there is not enough; with flag 1 or 2 it only checks. */
s32 apply_character_animation_distance_delta(Character *character, s32 flags, f32 amount)
{
    f32 needed;
    f32 available;
    f32 boost;
    f32 energy;
    s32 result = 1;

    if (amount <= 0.0f) {
        if (character->uses_reserve != 0 && !(flags & 16))
            return 1;
        if (character->action != -1 && !(flags & 2)) {
            character->energy -= amount;
            character->energy =
                character->energy_base < character->energy ? character->energy_base : character->energy;
            if (character->limited > 0 || character->opponent->limited > 0)
                character->energy =
                    get_limit(character) < character->energy ? get_limit(character) : character->energy;
            if (character->full_time <= 0.0f && character->energy == character->energy_base)
                character->full_time = 180.0f;
        }
        return 1;
    }
    if (!(flags & 4)) {
        amount *= character->cost_scale;
        amount = amount > 0.0f ? amount : 0.0f;
    }
    if (flags & 8) {
        if (character->double_cost > 0 || character->opponent->double_cost > 0)
            amount *= 2.0f;
        if (character->half_cost > 0 || character->opponent->half_cost > 0)
            amount *= 0.5f;
    }
    boost = character->boost_time;
    available = boost > 0.0f ? character->energy_base : character->energy;
    if (character->uses_reserve != 0) {
        needed = boost > 0.0f ? character->energy_base : character->energy_reserve;
        available = available > needed ? available
                                       : (boost > 0.0f ? character->energy_base : character->energy_reserve);
    }
    if (!(amount <= available))
        result = 0;
    if (flags & 1)
        return result;
    if (flags & 2)
        return result;
    if (character->free_actions != 0) {
        character->energy = character->energy_base;
        result = (s32)amount;
    } else {
        energy = character->energy;
        if (energy < amount) {
            character->energy = 0.0f;
            result = (s32)energy;
        } else {
            character->energy = energy - amount;
            result = (s32)amount;
        }
    }
    return result;
}
