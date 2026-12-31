#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Actor Actor;

typedef struct {
    u32 flags;
    u8 unknown_04[6];
    s16 length;
    u8 chance;
    u8 unknown_0D[0xB];
    u8 guard_rate;
    u8 move_rate;
} Attack;

typedef struct {
    u8 unknown_00[0xE];
    s16 delay;
    u8 unknown_10[0x10];
    Attack attack;
} Motion;

typedef struct {
    f32 position[4];
    u8 unknown_10[4];
    s32 flags;
} Target;

typedef struct {
    u8 unknown_00[220];

    struct {
        u8 unknown_00[1];
        s8 power;
        u8 unknown_02[18];
    } entries[1];
} Forms;

struct Actor {
    u8 unknown_000[0x650];
    f32 position[4];
    u8 unknown_660[0x510];
    s32 motion_id;
    u8 unknown_B74[0x30];
    s32 form;
    u8 unknown_BA8[8];
    s16 *selectors;
    u8 unknown_BB4[0xF8];
    s16 state;
    u8 unknown_CAE[0x6A2];
    s32 index;
    Actor *opponent;
    u8 unknown_1358[0x448];
    Motion *motion;
    u8 unknown_17A4[8];
    s32 phase;
    u8 unknown_17B0[0x10];
    f32 length;
    f32 maximum_length;
    u8 unknown_17C8[0xC];
    f32 distance;
    f32 locked_distance;
    u8 unknown_17DC[0xC];
    f32 energy;
    u8 unknown_17EC[0x60];
    f32 stun_time;
    u8 unknown_1850[0x1F0];
    f32 lock_time;
    u8 unknown_1A44[8];
    s32 is_locked;
    u8 unknown_1A50[0x90];
    Target *target;
    u8 unknown_1AE4[0x214];
    Forms *forms;
    u8 unknown_1CFC[0x2D5];
    s8 combo;
    u8 unknown_1FD2[0x1A];
    s16 item;
    u8 unknown_1FEE[0x25];
    s8 is_open;
    u8 unknown_2014[0x1C];
};

typedef struct {
    u8 unknown_000[0x7E2];
    s16 mode;
    u8 unknown_7E4[0x814C];
    f32 frame;
} Render;

typedef struct {
    u8 weights[3][9];
    u8 unknown_1B;
    u16 rates[8][9];
    u16 mode_rate_1;
    u16 state_rate_1;
    u16 length_rate_1;
    u16 armor_rate_1;
    u16 flag_rate_1;
    u8 first_limit_4;
    u8 second_limit_4;
    u16 first_rate_4;
    u16 second_rate_4;
    u16 state_rate_4;
    u16 low_rate_3;
    u16 high_rate_3;
    u16 target_rate_3;
    u16 flag_100_rate_3;
    u16 flag_200_rate_3;
    u16 flag_400_rate_3;
    u16 mode_rate_5;
    u16 special_rate_5;
    u16 near_rate_5;
    u16 count_rate_5;
    u16 low_rate_5;
    u16 high_rate_5;
    u16 back_rate_5;
    u8 near_chance;
    u8 length_rate_5;
    u8 time_1;
    u8 time_range_1;
    u8 time_9;
    u8 time_range_9;
    u8 middle_chance;
    u8 middle_time_9;
    u8 middle_time_range_9;
    u8 middle_time_2;
    u8 middle_time_range_2;
    u8 chance_9;
    u8 chance_5;
    u8 chance_2;
    u8 near_time_9;
    u8 near_time_range_9;
    u8 near_time_2;
    u8 near_time_range_2;
    u8 time_4;
    u8 time_range_4;
} Settings;

typedef struct {
    u8 unknown_00[8];
    Settings *settings;
    s16 *ranges;
    u8 unknown_10[0xC];
    s16 action;
    s16 mode;
    u8 unknown_20[8];
    f32 time;
    f32 unknown_2C;
    f32 delay;
    u8 unknown_34[0x20];
    f32 level;
    s16 score;
    u8 unknown_5A[2];
    s16 rank;
    s16 first;
    s16 last;
    s16 history[33];
    s8 is_quick;
    s8 is_waiting;
    u8 unknown_A6[0xF];
    s8 is_blocked;
    u8 unknown_B6[8];
    s16 reach;
} Record;

typedef struct {
    u8 unknown_00[0x15];
    u8 kind;
    s16 cost;
    u8 unknown_18[0x10];
} Metadata;

extern u32 advance_pseudorandom_state(s32);
extern s32 count_character_animation_selector_matches(s32, s32);
extern s32 evaluate_resource_action_limits(Actor *, s32 *);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern f32 measure_maximum_context_planar_distance(s32);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern s32 passes_character_render_state_gate(Actor *);
extern s8 D_00408900[];
extern u16 D_00408938[];
extern u16 D_00408948[];
extern Render *g_render_data_base;
extern Record D_00541920[];
extern Metadata g_character_action_metadata_records[];

static inline f32 get_distance(Actor *actor)
{
    return actor->lock_time > 0.0f ? actor->locked_distance : actor->distance;
}

static inline f32 get_power(Actor *actor)
{
    if (*actor->selectors != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        return 0.0f;
    return actor->forms->entries[actor->form].power * 1000;
}

static inline f32 absolute(f32 value)
{
    asm volatile { abs.s value, value }
    return value;
}

static inline f32 cross(f32 *a, f32 *b)
{
    return a[2] * b[0] - a[0] * b[2];
}

static inline f32 get_length(Actor *actor)
{
    return actor->length;
}

static inline f32 get_maximum_length(Actor *actor)
{
    return actor->maximum_length;
}

static inline f32 get_locked_distance(Actor *actor)
{
    return actor->locked_distance;
}

static inline Attack *get_attack(Actor *actor)
{
    if (actor->state == 15 && actor->motion != NULL)
        return &actor->motion->attack;
    return NULL;
}

static inline s32 find_range(s32 distance, s16 *ranges)
{
    if (distance < ranges[0])
        return 0;
    if ((f32)distance < 1.2f * ranges[1])
        return 1;
    return 2;
}

static inline s32 count_repeats(Record *record, Actor *opponent)
{
    s32 i;
    s32 count = 0;

    for (i = record->first; i != record->last;) {
        if (record->history[i] == opponent->motion_id) {
            if (++count == 5)
                break;
        }
        if (++i == 32)
            i = 0;
    }
    return count;
}

static inline u32 get_random(void)
{
    return advance_pseudorandom_state(32) / 10;
}

#define SCALE(rate) (weight = weight * (rate) >> 8)

/* Chooses by weighted chance what a computer fighter does next, and for how long. */
s32 select_character_render_fallback_action(void *data)
{
    Actor *actor;
    Actor *opponent;
    Record *record;
    Record *other;
    Settings *settings;
    s16 *ranges;
    Render *render;
    Target *target;
    f32 length;
    f32 limit;
    f32 distance;
    f32 power;
    Attack *attack;
    u8 *weights;
    s32 band;
    s32 count;
    s32 is_limited;
    s32 is_near;
    s32 is_armored;
    s32 kind;
    u16 *rates;
    s32 is_special;
    s32 is_back;
    s32 repeats;
    s32 total;
    s32 chances[6];
    s32 mode;
    s32 i;
    f32 rest;

    actor = data;
    opponent = actor->opponent;
    record = &D_00541920[actor->index];
    render = g_render_data_base;
    target = actor->target;
    other = &D_00541920[opponent->index];
    settings = record->settings;
    ranges = record->ranges;
    distance = get_distance(actor);
    limit = get_locked_distance(actor);
    power = get_power(actor);
    length = measure_maximum_context_planar_distance(0);
    if (record->mode == 9 && length < ranges[2])
        record->time = 0.0f;
    if (record->mode == 4 && distance == limit)
        record->time = 0.0f;
    count = 0;
    is_near = 0;
    is_limited = evaluate_resource_action_limits(opponent, &count);
    if (is_limited && length < ranges[0])
        is_near = 1;
    attack = get_attack(opponent);
    is_armored = 0;
    if (!is_limited && attack != NULL && (attack->flags & 0x14) == 0x14)
        is_armored = 1;
    if (!(record->time <= 0.0f)) {
        record->time -= render->frame;
        switch (record->mode) {
        case 1:
            if (attack != NULL) {
                if (is_near) {
                    s32 chance = attack->chance;
                    if (chance == 0) {
                        chance = 100;
                        if (opponent->motion->delay != 0)
                            chance = 50;
                    }
                    chance = chance * settings->near_chance / 100;
                    if (get_random() % 800 < chance)
                        record->time = 0.0f;
                }
                if (attack->flags & 0x100) {
                    s32 chance = settings->flag_rate_1 * 100 >> 8;
                    if (get_random() % 100 > chance)
                        record->time = 0.0f;
                }
            }
            break;
        case 4:
            if (opponent->state == 4) {
                f32 current = get_distance(actor);
                if (current < 1000.0f + get_power(actor) || current < record->reach)
                    record->time += render->frame;
            }
        case 9:
            if (is_armored)
                record->time = 0.0f;
            break;
        }
        if (!(record->time <= 0.0f))
            return record->mode;
    }
    if (!(record->delay <= 0.0f) && opponent->state == 16)
        return record->mode;
    record->time = 0.0f;
    record->unknown_2C = 0.0f;
    record->delay = 0.0f;
    rest = length;
    if (actor->state == 9)
        rest -= 20.0f;
    if (opponent->state == 9)
        rest -= 20.0f;
    rest = rest > 0.0f ? rest : 0.0f;
    band = find_range(rest, ranges);
    weights = settings->weights[band];
    kind = D_00408900[opponent->state];
    if (attack != NULL && (attack->flags & 0x10000002))
        kind = 0;
    rates = settings->rates[kind];
    if (attack != NULL && (attack->flags & 0x14) == 0x14 && (target == NULL || (target->flags & 1))) {
        if (band > 1)
            kind = 1;
        else
            kind = 5;
        rates = settings->rates[kind];
        attack = NULL;
    }
    is_special = 0;
    if (opponent->state == 9 || opponent->state == 5)
        is_special = 1;
    is_back = 0;
    if (opponent->state == 16 || is_phase_in_window_centered_at_180(opponent->phase, 180.0f))
        is_back = 1;
    repeats = count_repeats(other, opponent);
    total = 0;
    for (i = 0; i < 6; i++) {
        s32 weight = rates[i];
        switch (i) {
        case 1:
            if (!passes_character_render_state_gate(actor)) {
                weight = 0;
                break;
            }
            if (attack != NULL) {
                if (opponent->stun_time <= 0.0f && !is_near && !is_armored && !(attack->flags & 0x80))
                    SCALE(D_00408938[repeats]);
                if (attack->flags & 0x100)
                    SCALE(settings->flag_rate_1);
                if (record->is_quick == 0)
                    weight <<= 2;
            }
            if (record->mode == 9 && !is_special)
                SCALE(settings->mode_rate_1);
            if (actor->state == 26 && opponent->stun_time <= 0.0f)
                SCALE(settings->state_rate_1);
            if (!is_near && get_length(actor) < 0.2f * get_maximum_length(actor) &&
                opponent->stun_time <= 0.0f)
                SCALE(settings->length_rate_1);
            if (attack != NULL && (attack->flags & 0x10) && !(attack->flags & 4))
                weight >>= 4;
            if (is_armored && band > 0)
                SCALE(settings->armor_rate_1);
            if (!is_back) {
                s32 level = other->level;
                if (level >> 4)
                    SCALE((level >> 1) + 0x100);
            }
            break;
        case 2:
            if (attack != NULL && length < attack->length && band == 0)
                weight = weight * attack->move_rate / 100;
            if (is_armored || (target != NULL && !(target->flags & 1) && band < 2))
                weight >>= 3;
            break;
        case 4:
            if (record->is_blocked)
                weight = 0;
            else if (distance == limit)
                weight = 0;
            else if (actor->is_locked)
                weight = 0;
            else if (!(distance < limit * settings->first_limit_4 / 256.0f))
                SCALE(settings->first_rate_4);
            else if (band == 2 && distance < limit * settings->second_limit_4 / 256.0f)
                SCALE(settings->second_rate_4);
            if (record->reach > 0 && distance < record->reach)
                weight <<= 4;
            switch (opponent->state) {
            case 4:
            case 18:
            case 23:
                weight <<= 2;
                break;
            case 9:
                SCALE(settings->state_rate_4);
            default:
                if (band == 0)
                    weight >>= 2;
                break;
            }
            break;
        case 3:
            if (record->mode != 9 && is_special && !(length < ranges[3]) && band < 2) {
                if (other->rank < 3)
                    SCALE(settings->low_rate_3);
                else
                    SCALE(settings->high_rate_3);
            }
            if (attack != NULL && length < attack->length) {
                weight = weight * attack->guard_rate / 100;
                if (attack->flags & 0x400)
                    SCALE(settings->flag_400_rate_3);
                else if (attack->flags & 0x200)
                    SCALE(settings->flag_200_rate_3);
                else if (attack->flags & 0x100)
                    SCALE(settings->flag_100_rate_3);
            }
            if (target != NULL)
                SCALE(settings->target_rate_3);
            break;
        case 5:
            if (!is_back) {
                s32 level = other->level;
                if (level >> 4)
                    SCALE(0x100 - (level >> 1));
            }
            if (record->mode == 9 && !is_special)
                SCALE(settings->mode_rate_5);
            if (is_special && band == 0 && actor->state != 19)
                SCALE(settings->special_rate_5);
            if (actor->state != 19 && actor->state != 35) {
                if (is_near ||
                    (attack != NULL && (attack->flags & 0x10) && !(attack->flags & 4) && band == 0)) {
                    SCALE(settings->near_rate_5);
                    if (is_near)
                        SCALE(D_00408948[repeats]);
                }
            }
            if (count)
                SCALE(settings->count_rate_5);
            if (!(opponent->stun_time <= 0.0f)) {
                if (other->score < -1)
                    SCALE(settings->low_rate_5);
                else
                    SCALE(settings->high_rate_5);
            }
            if (record->action == 6)
                weight *= 100;
            if (is_phase_in_window_centered_at_180(opponent->phase, 180.0f) &&
                !is_phase_in_window_centered_at_180(actor->phase, 180.0f))
                SCALE(settings->back_rate_5);
            if (opponent->length <= 0.0f)
                weight = 0;
            if (band == 2 &&
                (get_length(actor) - get_length(opponent) < 0.5f * get_maximum_length(actor) || kind != 4))
                weight = weight * settings->length_rate_5 / 100;
            break;
        }
        chances[i] = (u32)(weight * weights[i]) >> 8;
        total += chances[i];
    }
    mode = 0;
    if (total != 0) {
        s32 rest = get_random() % total;
        mode = -1;
        do {
            rest -= chances[++mode];
        } while (rest >= 0 ? 1 : 0);
    }
    record->action = mode;
    switch (record->action) {
    case 0:
        mode = 0;
        if (actor->item != 0) {
            Metadata *metadata = &g_character_action_metadata_records[actor->item];
            if (band == 2 && opponent->state != 9 && target == NULL) {
                s32 chance = 10;
                switch (metadata->kind) {
                case 100:
                    if (((s32)actor->maximum_length - (s32)actor->length) * 2 < metadata->cost * 100)
                        chance = 0;
                    break;
                case 101:
                    if (3.0f * (limit - distance) < metadata->cost * 100)
                        chance = 0;
                    else if (distance < 1000.0f)
                        chance += (1000.0f - distance) / 10.0f;
                    break;
                case 102:
                    if (((s32)actor->maximum_length - (s32)actor->length) * 2 < metadata->cost * 100)
                        chance = 0;
                    break;
                case 103:
                    if ((s32)actor->energy * 2 < metadata->cost * 100)
                        chance = 0;
                    break;
                case 111:
                    if (actor->combo > 0 || opponent->combo > 0)
                        chance = 100;
                    else
                        chance = 0;
                    break;
                case 104:
                case 105:
                case 106:
                case 107:
                case 108:
                case 109:
                case 110:
                case 112:
                case 113:
                    break;
                }
                if (get_random() % 100 < chance)
                    mode = 0x30;
            }
        }
        break;
    case 1:
        mode = 1;
        record->time = settings->time_1 + get_random() % settings->time_range_1;
        break;
    case 2:
        if (other->is_blocked && !record->is_blocked && !actor->is_locked) {
            mode = 11;
            record->time = settings->time_9 + get_random() % settings->time_range_9;
        } else if (band == 2 || (band == 1 && opponent->is_open)) {
            mode = 9;
            record->time = settings->time_9 + get_random() % settings->time_range_9;
        } else if (opponent->state == 16) {
            mode = 2;
            record->time = 5 + get_random() % 5;
        } else if (band == 1) {
            s32 chance = get_random() % 100;
            if (!(opponent->stun_time <= 0.0f) && !(15.0f + attack->length <= length)) {
                mode = 6;
            } else if (chance < settings->middle_chance) {
                mode = 9;
                record->time = settings->middle_time_9 + get_random() % settings->middle_time_range_9;
            } else {
                mode = 2;
                record->time = settings->middle_time_2 + get_random() % settings->middle_time_range_2;
            }
        } else if (opponent->state == 15) {
            mode = 6;
        } else {
            s32 chance = get_random() % 100;
            if ((chance -= settings->chance_9) < 0) {
                mode = 9;
                record->time = settings->near_time_9 + get_random() % settings->near_time_range_9;
            } else if ((chance -= settings->chance_5) < 0) {
                mode = 5;
            } else if (chance < settings->chance_2) {
                mode = 2;
                record->time = settings->near_time_2 + get_random() % settings->near_time_range_2;
            } else {
                mode = 6;
            }
        }
        break;
    case 3: {
        f32 offset[4];
        f32 direction[4];
        f32 side;
        f32 *position = actor->position;

        vu_subtract(offset, opponent->position, position);
        normalize_xyz_copy_and_return_length(direction, offset);
        side = absolute(cross(direction, position));
        if (side < 150.0f && target != NULL) {
            vu_subtract(direction, position, target->position);
            if (-cross(offset, direction) >= 0.0f)
                mode = 8;
            else
                mode = 7;
        } else if (g_render_data_base->mode != 2 || side < 150.0f) {
            mode = 7 + (get_random() & 1);
        } else {
            if (-cross(offset, position) >= 0.0f)
                mode = 7;
            else
                mode = 8;
        }
        break;
    }
    case 4:
        mode = 4;
        record->time = settings->time_4 + get_random() % settings->time_range_4;
        break;
    case 5:
        mode = 0;
        break;
    }
    record->mode = mode;
    return mode;
}
