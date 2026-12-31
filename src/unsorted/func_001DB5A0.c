#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Item {
    u8 unknown_00[0x15];
    u8 kind;
    s16 values[9];
} Item;

typedef struct Character Character;

struct Character {
    u8 unknown_0000[0xD0];
    f32 velocity[4];
    u8 unknown_00E0[0x9ED];
    s8 energy_level;
    u8 unknown_0ACE[0x16];
    s16 flags;
    u8 unknown_0AE6[0x1C6];
    s16 state;
    u8 unknown_0CAE[6];
    s16 is_turned;
    u8 unknown_0CB6[0x69E];
    Character *opponent;
    u8 unknown_1358[0x4C];
    s16 guard;
    u8 unknown_13A6[0x406];
    s32 angle;
    u8 unknown_17B0[0x4E];
    s16 fall;
    u8 unknown_1800[4];
    f32 fall_speed;
    f32 fall_distance;
    u8 unknown_180C[4];
    f32 fall_height;
    f32 push;
    f32 push_speed;
    u8 unknown_181C[6];
    s16 was_turned;
    u8 unknown_1824[0x794];
    f32 item_bonus;
    u8 unknown_1FBC[0x34];
    s16 item;
    u8 unknown_1FF2[6];
    s8 side;
    s8 is_held;
    u8 unknown_1FFA[0xC];
    s8 is_weak;
    u8 unknown_2007[9];
    s8 is_boosted;
    u8 unknown_2011[2];
    s8 is_changing;
    u8 unknown_2014[5];
    s8 is_locked;
};

typedef struct Render {
    u8 unknown_0000[0x89B7];
    s8 mode;
    u8 unknown_89B8[2];
    s8 is_training;
} Render;

extern Item g_character_action_metadata_records[];
extern Render *g_render_data_base;
extern void apply_character_animation_distance_delta(Character *, s32, f32);
extern void apply_character_animation_value_delta(Character *, s32, f32);
extern void apply_character_health_delta(Character *, s32, s32);
extern void func_001DE180(Character *, s32);
extern void func_001EA470(s32, s32, s32, s32, f32, f32);
extern void set_character_animation_state_mode(Character *, s32);
extern void update_character_animation_heading(Character *, s32, f32);

static inline Item *get_record(Character *character)
{
    return g_character_action_metadata_records + character->item;
}

static inline Item *get_item(Character *character)
{
    if ((s32)character->item == 0)
        return NULL;
    return get_record(character);
}

static inline u8 get_item_kind(Character *character)
{
    Item *item = get_item(character);

    if (item)
        return item->kind;
    return 0;
}

static inline f32 clamp_ratio(f32 ratio)
{
    return ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio);
}

static inline s32 is_facing_away(Character *character)
{
    f32 angle = 360.0f * ((f32)character->angle / 65536.0f);

    if (angle > 90.0f && angle < 270.0f)
        return 1;
    return 0;
}

static inline void push_back(Character *character)
{
    character->was_turned = character->is_turned;
    character->push_speed = 0.85f * 0.3f;
    character->push = 1.0f;
    character->is_turned = 1;
}

static inline s32 can_transform(Character *character)
{
    if (character->side == -1)
        return 0;
    if (character->is_boosted == 0 && character->energy_level <= 0)
        return 0;
    switch (character->state) {
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x29:
    case 0x2A:
    case 0x2B:
        return 0;
    default:
        return 1;
    }
}

/* Applies the damage of a hit and picks the animation that shows it. */
s32 func_001DB5A0(Character *character, s32 strength, s32 power, s32 has_sound)
{
    s32 kind;
    s32 is_forced = 0;
    s32 is_guarding = 0;
    s32 animation = -1;
    s32 flags = 0;
    s32 sound = 0x1B;
    f32 damage;
    f32 value;

    if (strength < 2) {
        kind = 1;
        if (get_item_kind(character) == 0x6E)
            return -1;
    } else {
        kind = 2;
        flags |= 0xC000;
    }
    damage = power;
    if (get_item_kind(character) == 0x6D) {
        Item *item = get_item(character);
        f32 rate = item->values[0];

        damage *= clamp_ratio((100.0f - rate * (100.0f + character->item_bonus) / 100.0f) / 100.0f);
    }
    if (strength == 4) {
        strength = 1;
        is_forced = strength;
        damage = 0.0f;
        flags &= ~0xC000;
    }
    switch (character->state) {
    case 1:
    case 0x1A:
        if (strength < 2)
            strength = 0;
        else
            strength = 1;
        is_guarding = 1;
        break;
    case 0x12:
        if (character->is_held) {
            animation = 0x10;
            character->was_turned = character->is_turned;
            character->push_speed = 0.85f * 0.3f;
            character->push = 1.0f;
            character->is_turned = 1;
        } else {
            vu_clear(character->velocity);
            animation = 0x11;
        }
        sound = 0x1B;
        apply_character_health_delta(character, 0.5f * damage, 0x2170);
        strength = -1;
        break;
    case 0x13:
    case 0x2A:
    case 0x29:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x15:
    case 0x28:
    case 0x32:
    case 0x33:
        return -1;
    case 0x1B:
    case 0x16:
        return -1;
    case 0x10:
        if (strength >= 3) {
            animation = 0x14;
            character->is_turned = 0;
        } else {
            animation = 0x10;
            character->push_speed = 0.85f * 0.3f;
            character->push = 1.0f;
            character->is_turned = 1;
        }
        sound = 0x1B;
        apply_character_health_delta(character, damage, flags | 0x2170);
        strength = -1;
        break;
    case 0x14:
        if (character->opponent->state == 0x28 || character->opponent->is_locked)
            return -1;
    case 0x11:
    case 0x17:
    case 0x18:
        push_back(character);
        animation = 0x10;
        sound = 0x1B;
        apply_character_health_delta(character, damage, flags | 0x2170);
        strength = -1;
        break;
    case 0xF:
    case 0x31:
        if ((character->flags & 0x40) && strength < 2)
            strength++;
        if (character->is_weak) {
            if (strength < 3)
                strength++;
            flags |= 1;
        }
        break;
    case 4:
        if (strength < 3)
            strength++;
        flags |= 1;
        break;
    case 0x19:
        if ((character->flags & 0x40) && strength < 2)
            strength++;
        break;
    default:
        if ((character->flags & 0x40) && strength < 2)
            strength++;
        if (character->guard <= -1 && g_render_data_base->mode != 3 && g_render_data_base->is_training) {
            if (strength < 3)
                strength++;
            flags |= 1;
        }
        break;
    }
    if (is_forced && !is_guarding) {
        strength = 2;
        if (!character->is_changing)
            set_character_animation_state_mode(character, 1);
    }
    switch (strength) {
    case 1:
        if (is_guarding) {
            apply_character_health_delta(character, damage, 0x3174);
            character->fall_speed = 0.85f * 3.0f;
            character->is_turned = 0;
            character->fall = 0xC;
            character->fall_distance = 25.0f;
            character->fall_height = 25.0f;
            sound = 0xF;
            animation = 0x1A;
        } else {
            apply_character_health_delta(character, damage, flags | 0x2170);
            sound = 0x1B;
            if (character->side == -1) {
                character->was_turned = 0;
                character->push_speed = 0.85f * 0.3f;
                character->push = 1.5f;
                character->is_turned = 1;
                animation = 0x10;
            } else {
                if (is_facing_away(character)) {
                    character->is_turned = 1;
                    character->fall = 0xE;
                } else {
                    character->is_turned = 0;
                    character->fall = 8;
                }
                character->fall_speed = 0.85f;
                character->fall_distance = 10000.0f;
                character->fall_height = 5.0f;
                animation = 0x19;
            }
        }
        break;
    case 2:
        character->was_turned = 0;
        character->push_speed = 0.85f * 0.3f;
        character->push = 1.6f;
        character->is_turned = 1;
        if (flags & 1) {
            character->push_speed = 0.85f * 0.15f;
            character->push = 1.8f;
        }
        animation = 0x10;
        apply_character_health_delta(character, damage, flags | 0x2170);
        sound = 0x1B;
        break;
    case 3:
        character->is_turned = 0;
        animation = 0x14;
        apply_character_health_delta(character, damage, flags | 0x2170);
        sound = 0x1B;
        break;
    case 0:
    default:
        character->fall = 0;
        character->fall_speed = 0.85f;
        character->fall_distance = 20.0f;
        character->fall_height = 5.0f;
        apply_character_health_delta(character, 0.5f * damage, 0xA0);
        animation = 0x1A;
        sound = 0x1C;
        break;
    case -1:
        break;
    }
    if (has_sound)
        func_001EA470(1, sound, 0, 0, 0.0f, 1.0f);
    if (animation == 0x10) {
        update_character_animation_heading(character, 0, 1e-6f);
        if (is_facing_away(character))
            character->push_speed = -character->push_speed;
    }
    if (character->side < 2)
        return animation;
    switch (kind) {
    case 1:
        if (can_transform(character)) {
            func_001DE180(character, 0);
            animation = -1;
        }
        break;
    case 2:
        value = 0.0f;
        switch (animation) {
        case 0x14:
            value = 100.0f;
        case 0x10:
            apply_character_animation_value_delta(character, 1, value);
            break;
        case 0x1A:
            apply_character_animation_distance_delta(character, 0, -500.0f);
            break;
        }
        break;
    }
    return animation;
}
