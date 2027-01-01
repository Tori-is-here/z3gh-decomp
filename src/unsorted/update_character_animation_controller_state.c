#include "m2c_prelude.h"

typedef struct Level {
    u8 unknown_000[0x11E];
    u8 minimum;
    u8 rate;
} Level;

typedef struct Personality {
    u8 unknown_00[8];
    void **scripts;
    u8 unknown_0C[4];
    Level **levels;
} Personality;

typedef struct Controller {
    u8 unknown_00[4];
    Personality *personality;
    Level *level;
    void *script;
    u8 unknown_10[5];
    s8 form;
    s8 lowest_level;
    s8 level_index;
    f32 level_timer;
    s16 rule;
    u8 unknown_1E[4];
    s16 reaction;
    u8 unknown_24[4];
    f32 delay;
    f32 unknown_2C;
    f32 unknown_30;
    s8 action;
    s8 is_hit;
    s8 is_falling;
    s8 combo_state;
    s8 is_attack_blockable;
    s8 has_seen_attack;
    s16 attack;
    u8 unknown_3C[6];
    s8 unknown_42;
    u8 unknown_43[5];
    f32 unknown_48;
    f32 unknown_4C;
    f32 idle_time;
    f32 unknown_54;
    s16 fall_count;
    s16 unknown_5A;
    s16 combo_count;
    s16 read;
    s16 write;
    s16 attacks[32];
    s8 can_reach;
    s8 power_short;
    s8 power_long;
    u8 unknown_A5;
    s16 attack_power;
    s16 defense_power;
    s8 is_guard_broken;
    u8 unknown_AB;
    f32 unknown_AC;
    f32 unknown_B0;
    u8 unknown_B4;
    s8 unknown_B5;
    u8 unknown_B6[6];
    s16 item_index;
    s16 item_amount;
} Controller;

typedef struct Item {
    s16 id;
    u8 unknown_02[4];
    s8 kind;
    u8 unknown_07[2];
    s8 cost;
    u8 unknown_0A[10];
} Item;

typedef struct Setup {
    u8 unknown_00[0xD4];
    Item items[8];
} Setup;

typedef struct Attack {
    s32 flags;
    u8 unknown_04[6];
    s16 reach;
    u8 unknown_0C[0xF];
    u8 age;
} Attack;

typedef struct Hit {
    u8 unknown_00[0x20];
    Attack attack;
} Hit;

typedef struct Character {
    u8 unknown_0000[0xB70];
    s32 attack;
    u8 unknown_0B74[0x28];
    s32 form;
    u8 unknown_0BA0[4];
    s32 item_index;
    u8 unknown_0BA8[8];
    s16 *selector;
    u8 unknown_0BB4[0xA4];
    f32 frame;
    u8 unknown_0C5C[0x50];
    s16 action;
    u8 unknown_0CAE[0xA];
    f32 length;
    u8 unknown_0CBC[0x694];
    s32 player;
    struct Character *opponent;
    u8 unknown_1358[0x448];
    Hit *hit;
    u8 unknown_17A4[0x30];
    f32 unknown_17D4;
    f32 unknown_17D8;
    u8 unknown_17DC[8];
    f32 unknown_17E4;
    u8 unknown_17E8[0x64];
    f32 fall_time;
    u8 unknown_1850[0x1D0];
    f32 speed;
    u8 unknown_1A24[0x14];
    s16 power;
    u8 unknown_1A3A[6];
    f32 unknown_1A40;
    u8 unknown_1A44[0x2B4];
    Setup *setup;
    u8 unknown_1CFC[0x2D9];
    s8 is_strong;
    s8 is_weak;
    u8 unknown_1FD7[0x39];
    s8 is_transformed;
} Character;

typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 step;
} Render;

typedef struct Record {
    u8 unknown_00[0xF];
    u8 amount;
    u8 unknown_10[0x18];
} Record;

extern Render *g_render_data_base;
extern Controller D_00541920[];
extern Record g_character_action_metadata_records[];
extern s32 count_character_animation_selector_matches(s32, s32);
extern f32 measure_maximum_context_planar_distance(s32);
extern u32 advance_pseudorandom_state(s32);
extern f32 get_fixed_character_motion_duration(Character *);
extern s32 get_character_status_property_value(Character *, s32);
extern s32 evaluate_character_resource_selector(Character *, s32);

static inline Level *get_level(Controller *controller)
{
    return controller->level;
}

static inline f32 max_f32(f32 a, f32 b)
{
    return a > b ? a : b;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

static inline f32 get_energy(Character *character)
{
    return character->unknown_1A40 > 0.0f ? character->unknown_17D8 : character->unknown_17D4;
}

static inline f32 get_other_energy(Character *character)
{
    return character->unknown_1A40 > 0.0f ? character->unknown_17D8 : character->unknown_17E4;
}

static inline Attack *get_attack(Character *character)
{
    return character->hit != NULL ? &character->hit->attack : NULL;
}

static inline f32 get_delay(void)
{
    return (f32)(advance_pseudorandom_state(0x20) / 10 % 5);
}

static inline void add_reaction(Controller *controller, s16 amount)
{
    controller->reaction += amount;
}

static inline void subtract_reaction(Controller *controller, s16 amount)
{
    controller->reaction -= amount;
    if (controller->reaction < 30)
        controller->reaction = 30;
}

/* Updates what the computer opponent knows about its character: which attacks it has seen and used, whether
 * it was hit, falls or can reach the other one, its energy and its item. */
void update_character_animation_controller_state(void *data)
{
    Attack *attack;
    f32 distance;
    Character *character;
    Character *opponent;
    Controller *controller;
    Controller *other;
    s32 previous;
    f32 scale;
    f32 length;
    s32 state;
    f32 energy;
    f32 power;
    f32 cost;
    Level *level;
    Render *render;

    character = data;
    render = g_render_data_base;
    opponent = character->opponent;
    controller = &D_00541920[character->player];
    other = &D_00541920[opponent->player];
    level = get_level(controller);
    energy = get_energy(character);
    power = get_energy(character);

    if (character->is_transformed != 0)
        power = MAX(power, get_other_energy(character));
    if (*character->selector != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        cost = 0.0f;
    else
        cost = character->setup->items[character->item_index].cost * 1000;
    distance = measure_maximum_context_planar_distance(0);
    if (controller->form != character->form) {
        controller->form = character->form;
        controller->script = controller->personality->scripts[controller->form];
    }
    attack = get_attack(opponent);
    if (controller->unknown_42 != -1)
        controller->unknown_4C += render->step;
    if (controller->level_timer > 0.0f) {
        controller->level_timer -= render->step;
        if (controller->level_timer <= 0.0f) {
            controller->level_timer = 0.0f;
            if (controller->level_index > controller->lowest_level)
                controller->level_index--;
            if (controller->level_index > controller->lowest_level)
                controller->level_timer = 600.0f;
            controller->level = controller->personality->levels[controller->level_index];
            if (controller->reaction < controller->level->minimum)
                controller->reaction = controller->level->minimum;
        }
    }
    if (controller->action != character->action) {
        if (character->action == 14 || (character->action >= 0x10 && character->action <= 0x33)) {
            controller->delay = 0.0f;
            controller->unknown_2C = 0.0f;
            controller->unknown_30 = 0.0f;
            controller->rule = -1;
            controller->is_falling = 0;
            controller->combo_state = 0;
            controller->is_attack_blockable = 0;
            controller->attack = -1;
            controller->unknown_48 = 0.0f;
            controller->unknown_42 = -1;
            controller->unknown_4C = 0.0f;
        }
    }
    if (controller->rule <= 2 && controller->rule != 1 && other->has_seen_attack != 0) {
        controller->delay = 0.0f;
        controller->rule = -1;
        controller->attack = -1;
    }
    previous = controller->action;
    controller->action = character->action;
    if (character->action != 15) {
        controller->attack = -1;
        controller->is_attack_blockable = 0;
    }
    if (character->action == 9 && !(controller->delay < 5.0f)) {
        switch (opponent->action) {
        case 15:
            if (attack != NULL && !(attack->flags & 0x10) && (f32)(attack->reach + 20) < distance)
                controller->delay = get_delay();
            break;
        case 7:
        case 8:
            controller->delay = get_delay();
            break;
        case 5:
            if (!(distance < 40.0f))
                break;
        case 9:
            controller->delay = get_delay();
            break;
        }
    }
    if (controller->is_hit != 0 && character->action != 0x1B && character->action != 0x1D) {
        s32 step = (controller->reaction - 15) / 5;
        s32 limit = character->power / (step * (step + 1) / 2 + 12);

        if (limit > 20)
            limit = 20;
        if (character->action == 0x1C || character->action == 0x1E) {
            s32 amount = level->rate * (24 - limit) / 20;

            if (amount <= 3)
                amount = 4;
            add_reaction(controller, amount);
        } else {
            s32 amount = level->rate * (24 - limit) / 40;

            if (amount <= 1)
                amount = 2;
            subtract_reaction(controller, amount);
            if (controller->reaction < level->minimum)
                controller->reaction = level->minimum;
        }
        controller->is_hit = 0;
    }
    if (character->action == 1)
        controller->idle_time += render->step;
    else if (character->action != 0x1A && character->action != 0)
        controller->idle_time = 0.0f;
    if (!(character->fall_time < 0.0f))
        controller->unknown_5A++;
    if (controller->is_falling == 0) {
        if (character->fall_time > 0.0f && !(character->length - character->fall_time < 10.0f))
            controller->is_falling = 1;
    } else if (!(character->length - character->fall_time < 30.0f)) {
        if (controller->fall_count >= -4) {
            controller->fall_count--;
        } else if (character->action != 15) {
            if (controller->fall_count >= -4)
                controller->fall_count--;
            controller->is_falling = 0;
        } else if (character->fall_time < 0.0f) {
            if (controller->fall_count < 5)
                controller->fall_count++;
            controller->is_falling = 0;
        }
    }
    state = controller->combo_state;
    if (state == 0) {
        if (character->action == 9)
            controller->combo_state = 1;
    } else {
        switch (character->action) {
        default:
            controller->combo_state = 0;
            break;
        case 9:
            break;
        case 10:
            if ((s8)state <= 1) {
                if (controller->combo_count < 7)
                    controller->combo_count++;
                controller->combo_state = 2;
            }
            if (controller->combo_state <= 2 && character->frame > 4.0f) {
                controller->combo_count -= 2;
                if (controller->combo_count < 0)
                    controller->combo_count = 0;
                controller->combo_state = 3;
            }
            break;
        case 15:
            if ((s8)state <= 1 && controller->combo_count > 0)
                controller->combo_count--;
            controller->combo_state = 0;
            break;
        }
    }
    if (character->action == 7 || character->action == 8) {
        if (controller->unknown_54 < 255.0f)
            controller->unknown_54 += 2.0f * render->step;
        else
            controller->unknown_54 = 256.0f;
    } else if (character->action <= 9) {
        if (controller->unknown_54 <= 257.0f)
            controller->unknown_54 = 0.0f;
        else if (controller->unknown_54 < 1.0f)
            controller->unknown_54 = 1.0f;
    }
    if (character->action == 15 && character->attack != controller->attack && !(character->frame < 2.0f)) {
        controller->has_seen_attack = 1;
        controller->attack = character->attack;
        controller->attacks[controller->write] = controller->attack;
        controller->write = (controller->write + 1) % 32;
        if (controller->read == controller->write)
            controller->read = (controller->read + 1) % 32;
        controller->is_attack_blockable = 0;
        if (character->hit != NULL) {
            Attack *own = &character->hit->attack;

            if (own != NULL && (own->flags & 2))
                controller->is_attack_blockable = 1;
            if (own->age <= 254)
                own->age++;
        }
        switch (other->rule) {
        case 7:
            other->rule = -1;
        }
        controller->unknown_5A = 0;
        controller->unknown_4C = 0.0f;
    } else {
        controller->has_seen_attack = 0;
    }
    controller->can_reach = energy > cost ? 1 : 0;
    scale = 1.0f;
    if (character->is_strong > 0 || opponent->is_strong > 0)
        scale *= 2.0f;
    if (character->is_weak > 0 || opponent->is_weak > 0)
        scale *= 0.5f;
    length = max_f32(300.0f * character->speed, 1.0f);
    controller->power_short = power / (length * scale);
    length = max_f32(character->speed * get_fixed_character_motion_duration(character), 1.0f);
    controller->power_long = power / (length * scale);
    controller->attack_power = get_character_status_property_value(character, 8);
    controller->defense_power = get_character_status_property_value(character, 9);
    if (controller->unknown_AC > 0.0f)
        controller->unknown_AC -= render->step;
    if (character->action == 0x27 && previous != 0x27 && controller->is_guard_broken == 0) {
        controller->is_guard_broken = 1;
        controller->unknown_B0 = -1.0f;
    } else {
        controller->is_guard_broken = 0;
    }
    if (controller->item_index != character->item_index) {
        s32 index;
        s32 next;
        Item *items;

        controller->item_index = character->item_index;
        index = character->item_index;
        items = character->setup->items;
        next = index + 1;
        if (next <= 7) {
            if (items[index].kind != 6 && items[index].kind != 7 && items[index].kind != 4 &&
                items[index + 1].kind != 0 && items[index + 1].kind != 4) {
                Item *following = &items[next];

                if (evaluate_character_resource_selector(character, following->id) > 0) {
                    Record *record = &g_character_action_metadata_records[following->id];

                    controller->item_amount = record->amount * 100;
                }
            }
        }
    }
    controller->unknown_B5 = character->is_transformed;
}
