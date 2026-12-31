#include "m2c_prelude.h"

typedef struct Item {
    u8 unknown_00[0x15];
    u8 kind;
    s16 values[9];
} Item;

typedef struct Setup {
    u8 unknown_00[0x34];
    s16 count;
    s16 items[7];
    s16 attack;
    s16 defense;
    s16 unknown_48;
    s16 cost;
} Setup;

typedef struct Form {
    s8 attack;
    s8 base_level;
    u8 unknown_02[18];
} Form;

typedef struct FormTable {
    u8 unknown_00[0xDC];
    Form forms[1];
} FormTable;

typedef struct Character {
    u8 unknown_0000[0xBA4];
    s32 form;
    u8 unknown_0BA8[0x7A8];
    s32 player;
    u8 unknown_1354[0x46C];
    f32 health;
    f32 full_health;
    u8 unknown_17C8[0xC];
    f32 energy;
    f32 bonus_energy;
    u8 unknown_17DC[8];
    f32 least_energy;
    u8 unknown_17E8[0x224];
    s32 attack;
    s32 defense;
    s32 cost;
    f32 attack_rate;
    f32 defense_rate;
    f32 cost_rate;
    u8 unknown_1A24[0x1C];
    f32 bonus_time;
    u8 unknown_1A44[0x2B0];
    Setup *setup;
    FormTable *table;
    s32 number;
    u8 unknown_1D00[0x2B8];
    f32 item_bonus;
    u8 unknown_1FBC[7];
    s8 attack_count;
    s8 mixed_count;
    u8 unknown_1FC5[3];
    s8 defense_count;
    u8 unknown_1FC9[0x1D];
    s16 attack_item;
    s16 defense_item;
    s16 mixed_item;
    u8 unknown_1FEC[4];
    s16 item;
    f32 item_time;
    u8 unknown_1FF8[0x18];
    s8 transformed;
} Character;

typedef struct Progress {
    u8 unknown_00[0x3A];
    s16 attack_percent;
    s16 defense_percent;
    u8 unknown_3E[0x96];
    s32 cost;
    s32 attack;
    s32 defense;
    f32 full_time;
    f32 time;
} Progress;

typedef struct Render {
    u8 unknown_0000[0x8948];
    f32 time;
} Render;

typedef struct Exception {
    s32 number;
    s32 form;
    s32 value;
} Exception;

extern Item g_character_action_metadata_records[];
extern Render *g_render_data_base;
extern Exception g_character_animation_action_map_004209D0[];
extern Progress *func_0021EC70(s32);

static inline f32 add_bonus(Character *character, f32 value)
{
    return value * (100.0f + character->item_bonus) / 100.0f;
}

static inline s32 count_steps(Render *render, s32 seconds)
{
    s32 steps = 1.0f + render->time / (seconds * 60);

    return steps < 4 ? steps : 4;
}

static inline f32 at_least_zero(f32 value)
{
    if (value > 0.0f)
        return value;
    return 0.0f;
}

static inline Item *get_item(s32 number)
{
    return number == 0 ? NULL : &g_character_action_metadata_records[number];
}

static inline Form *get_form(Character *character)
{
    return &character->table->forms[character->form];
}

static inline s32 find_exception(s32 number, s32 form)
{
    Exception *entry = g_character_animation_action_map_004209D0;

    if (form < 0) /* the original assigns the table twice */
        entry = g_character_animation_action_map_004209D0;
    while (entry->number != -1) {
        if (number == entry->number && form >= entry->form)
            return entry->value;
        entry++;
    }
    return 0;
}

static inline f32 get_energy(Character *character)
{
    return character->bonus_time > 0.0f ? character->bonus_energy : character->energy;
}

static inline f32 get_least_energy(Character *character)
{
    return character->bonus_time > 0.0f ? character->bonus_energy : character->least_energy;
}

static inline s32 to_percent(f32 rate)
{
    return (s32)(100.0f * (rate + (rate >= 0.0f ? 0.005f : -0.005f))) + 100;
}

/* Works out attack, defense and ki cost of a character from its capsules, the
 * item in use, its form and its energy. */
void func_001DEF20(Character *character)
{
    Render *render = g_render_data_base;
    Item *item;
    Progress *progress;
    s32 attack;
    s32 defense;
    s32 i;
    s32 count;

    character->attack = character->setup->attack;
    character->defense = character->setup->defense;
    character->cost = 100 - character->setup->cost;
    for (i = 0; i < character->setup->count; i++) {
        s32 steps;

        if (character->setup->items[i] <= 0)
            break;
        item = &g_character_action_metadata_records[character->setup->items[i]];
        switch (item->kind) {
        case 1:
            character->attack += add_bonus(character, item->values[0]);
            break;
        case 2: {
            s16 *values = item->values;

            steps = count_steps(render, values[1]);
            character->attack += steps * add_bonus(character, values[0]);
            break;
        }
        case 3: {
            s16 *values = item->values;

            if (render->time < values[1] * 60)
                character->attack += add_bonus(character, values[0]);
            break;
        }
        case 4: {
            s16 *values = item->values;

            if (character->health <= character->full_health / (3000.0f / (100.0f * values[1])))
                character->attack += add_bonus(character, values[0]);
            break;
        }
        case 5:
            character->attack += add_bonus(character, item->values[0]);
            break;
        case 6:
            character->attack += item->values[0] * (character->attack_count - 1);
            break;
        case 7:
            character->attack += item->values[0] * (character->mixed_count - 1);
            break;
        case 8:
            character->defense += add_bonus(character, item->values[0]);
            break;
        case 9: {
            s16 *values = item->values;

            steps = count_steps(render, values[1]);
            character->defense += steps * add_bonus(character, values[0]);
            break;
        }
        case 10: {
            s16 *values = item->values;

            if (render->time < values[1] * 60)
                character->defense += add_bonus(character, values[0]);
            break;
        }
        case 11:
            character->defense += item->values[0] * (character->defense_count - 1);
            break;
        case 12:
        case 14:
            character->attack += add_bonus(character, item->values[0]);
            character->defense += add_bonus(character, item->values[1]);
            break;
        case 13: {
            s16 *values = item->values;

            steps = count_steps(render, values[2]);
            character->attack += steps * add_bonus(character, values[0]);
            character->defense += steps * add_bonus(character, values[1]);
            break;
        }
        case 21:
            character->cost = 0.01f * (character->cost * (100.0f - add_bonus(character, item->values[0])));
            break;
        case 30:
            count = character->attack_count - 1;
            item = &g_character_action_metadata_records[character->attack_item];
            character->attack += item->values[0] * count;
            count = character->mixed_count - 1;
            item = &g_character_action_metadata_records[character->mixed_item];
            character->attack += item->values[0] * count;
            count = character->defense_count - 1;
            item = &g_character_action_metadata_records[character->defense_item];
            character->defense += item->values[0] * count;
            break;
        }
    }
    item = get_item(character->item);
    if (item != NULL) {
        f32 length;
        s32 more;
        s32 less;

        progress = func_0021EC70(character->player);
        length = -1.0f;
        switch (item->kind) {
        case 0x68:
            more = add_bonus(character, item->values[0]);
            character->cost -= more;
            length = 60.0f * item->values[1];
            progress->cost = more;
            break;
        case 0x69:
        case 0x6A:
            more = add_bonus(character, item->values[0]);
            character->attack += more;
            length = 60.0f * item->values[1];
            progress->attack = more;
            break;
        case 0x6B:
            more = add_bonus(character, item->values[0]);
            less = -item->values[1] * (100.0f - character->item_bonus) / 100.0f;
            character->attack += more;
            character->defense += less;
            progress->attack = more;
            progress->defense = less;
            break;
        case 0x6C:
            more = add_bonus(character, item->values[0]);
            character->defense += more;
            length = 60.0f * item->values[1];
            progress->defense = more;
            break;
        case 0x6D:
        case 0x6E:
        case 0x70:
            length = 60.0f * item->values[0];
            break;
        case 0x6F:
            break;
        }
        if (length > 0.0f) {
            f32 end = character->item_time + length;

            progress->full_time = length;
            progress->time = end - render->time;
            progress->time = at_least_zero(progress->time);
            if (render->time >= end)
                character->item = 0;
        }
    }
    character->attack += (f32)get_form(character)->attack;
    if (find_exception(character->number, character->form) != 1) {
        f32 energy = get_energy(character);
        s32 amount;
        s32 level;
        s32 base_level;
        s32 more;
        s32 less;

        if (character->transformed != 0)
            energy = energy > get_least_energy(character) ? energy : get_least_energy(character);
        amount = energy;
        level = amount / 1000;
        base_level = character->table->forms[character->form].base_level;
        less = (level - base_level) * 2;
        more = less;
        if (level == 7 && base_level != 7)
            more = less + 2;
        if (more <= 0)
            more = 0;
        if (less >= 0)
            less = 0;
        character->attack += more;
        character->defense += less;
    }
    character->cost_rate = 0.01f * character->cost;
    character->attack_rate = 0.01f * character->attack;
    character->defense_rate = 0.01f * character->defense;
    progress = func_0021EC70(character->player);
    attack = to_percent(character->attack_rate);
    defense = to_percent(character->defense_rate);
    progress->attack_percent = attack;
    progress->defense_percent = defense;
}
