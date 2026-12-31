#include "m2c_prelude.h"

typedef struct Item {
    u8 unknown_00[0x15];
    u8 kind;
    s16 values[9];
} Item;

typedef struct Character {
    u8 unknown_0000[0x1350];
    s32 player;
    u8 unknown_1354[0x470];
    f32 full_health;
    u8 unknown_17C8[0x7F0];
    f32 item_bonus;
    u8 unknown_1FBC[0x32];
    s16 next_item;
    s16 item;
    f32 item_time;
} Character;

typedef struct Progress {
    u8 unknown_00[0xD0];
    s32 health;
    s32 energy;
    s32 attack;
    s32 defense;
    f32 time;
    f32 full_time;
} Progress;

typedef struct Event {
    s32 player;
    s32 kind;
    s32 unknown_08[2];
} Event;

typedef struct Render {
    u8 unknown_0000[0x8948];
    f32 time;
} Render;

extern Item g_character_action_metadata_records[];
extern Render *g_render_data_base;
extern u32 advance_pseudorandom_state(s32);
extern s32 apply_character_animation_distance_delta(Character *, s32, f32);
extern void apply_character_animation_value_delta(Character *, s32, f32);
extern void apply_character_health_delta(Character *, s32, s32);
extern void evaluate_character_animation_condition(Character *, s32);
extern Progress *func_0021EC70(s32);
extern void func_0022AA80(s32, Event *);
extern void func_001EA470(s32, s32, s32, s32, f32, f32);

static inline s32 at_least_one(s32 amount)
{
    return amount > 1 ? amount : 1;
}

static inline f32 add_bonus(Character *character, f32 value)
{
    return value * (100.0f + character->item_bonus) / 100.0f;
}

/* Applies the item that a character has asked for. */
void func_001DE890(Character *character)
{
    Item *item;
    Progress *progress;
    Event event;
    s32 amount;
    s32 cost;
    f32 less;
    f32 more;

    if (character->next_item == 0)
        return;
    character->item = character->next_item;
    character->next_item = 0;
    character->item_time = g_render_data_base->time;
    evaluate_character_animation_condition(character, 2);
    item = &g_character_action_metadata_records[character->item];
    if (item->kind == 0x71) {
        character->item = (advance_pseudorandom_state(32) / 10 & 0xF) + 0x242;
        item = &g_character_action_metadata_records[character->item];
    }
    progress = func_0021EC70(character->player);
    switch (item->kind) {
    case 0x64:
        if (item->values[0] >= 0)
            amount = 0.5f + add_bonus(character, item->values[0] * 100);
        else
            amount = add_bonus(character, character->full_health / -item->values[0]);
        amount = at_least_one(amount);
        apply_character_health_delta(character, -amount, 0);
        progress->health = amount;
        character->item = 0;
        break;
    case 0x65:
        amount = 0.5f + add_bonus(character, item->values[0] * 100);
        amount = at_least_one(amount);
        apply_character_animation_distance_delta(character, 16, -amount);
        progress->energy = amount;
        character->item = 0;
        break;
    case 0x66: {
        s16 *values = item->values;

        if (values[0] >= 0)
            amount = 0.5f + add_bonus(character, values[0] * 100);
        else
            amount = add_bonus(character, character->full_health / -values[0]);
        amount = at_least_one(amount);
        cost = 0.5f + add_bonus(character, values[1] * 100);
        cost = at_least_one(cost);
        apply_character_health_delta(character, -amount, 0);
        apply_character_animation_distance_delta(character, 16, -cost);
        progress->health = amount;
        progress->energy = cost;
        character->item = 0;
        break;
    }
    case 0x67:
        amount = add_bonus(character, item->values[0] * 100);
        amount = at_least_one(amount);
        apply_character_animation_value_delta(character, 0, -amount);
        character->item = 0;
        break;
    case 0x68:
        progress->energy = add_bonus(character, item->values[0]);
        progress->full_time = item->values[1];
        progress->time = item->values[1];
        break;
    case 0x69:
    case 0x6A:
        progress->attack = add_bonus(character, item->values[0]);
        progress->full_time = 60.0f * item->values[1];
        progress->time = 60.0f * item->values[1];
        break;
    case 0x6B:
        less = -item->values[1] * (100.0f - character->item_bonus) / 100.0f;
        more = add_bonus(character, item->values[0]);
        progress->attack = more;
        progress->defense = less;
        break;
    case 0x6C:
        progress->defense = add_bonus(character, item->values[0]);
        progress->full_time = 60.0f * item->values[1];
        progress->time = 60.0f * item->values[1];
        break;
    case 0x6D:
    case 0x6E:
    case 0x70:
        progress->full_time = 60.0f * item->values[0];
        progress->time = 60.0f * item->values[0];
        break;
    case 0x6F:
        break;
    default:
        return;
    }
    event.player = character->player;
    event.kind = item->kind;
    func_0022AA80(0x32, &event);
    func_001EA470(1, 0x27, 0, 0, 0.0f, 1.0f);
}
