#include "m2c_prelude.h"

extern s32 func_001D88E0(u8 *);
u32 advance_pseudorandom_state(s32);
s32 count_character_animation_selector_matches(void *, s32);
extern s32 evaluate_character_resource_selector(u8 *, s32);
s32 evaluate_resource_action_limits(void *, s32 *);
f32 get_fixed_character_motion_duration(void *);
extern s32 is_character_pair_motion_action_ready(u8 *);
s32 is_phase_in_window_centered_at_180(s32, f32);
extern s32 lookup_animation_hyper_mode_mask(void);
extern f32 measure_maximum_context_planar_distance(const void *);
s32 func_00232EC0(u8 *);
extern s8 D_00408900[];
extern u16 D_00408960[];
extern f32 D_00427A38;
extern u8 g_character_action_metadata_records[];

typedef struct ActionOption ActionOption;

typedef struct {
    s16 option_count;
    s16 eligible_count;
    u8 unknown_04[2];
    s8 runtime_slot;
    u8 alternate_mode;
    ActionOption **all_options;
    ActionOption **eligible_options;
    s16 *candidate_indices;
    s16 *candidate_flags;
} ActionRequest;

typedef struct GateNode {
    u8 unknown_00[0x10];
    f32 time;
    s32 flags;
    struct GateNode *next;
    s32 kind;
} GateNode;

typedef struct ActionRuntime {
    u8 unknown_00[0xE];
    s16 subtype;
    u8 unknown_10[0x10];
    s32 flags;
    u8 unknown_24[8];
    u8 chance;
} ActionRuntime;

typedef struct Actor {
    u8 unknown_00[0xD4];
    f32 unknown_D4;
    u8 unknown_D8[0x57C];
    f32 height;
    u8 unknown_658[0x544];
    s32 animation;
    u8 unknown_BA0[0x4];
    s32 unknown_BA4;
    u8 unknown_BA8[0x8];
    s16 *unknown_BB0;
    u8 unknown_BB4[0xA4];
    f32 unknown_C58;
    u8 unknown_C5C[0x50];
    s16 motion;
    u8 unknown_CAE[0x6A2];
    s32 player;
    struct Actor *opponent;
    u8 unknown_1358[0x448];
    ActionRuntime *action;
    u8 unknown_17A4[0x8];
    s32 unknown_17AC;
    u8 unknown_17B0[0x10];
    f32 unknown_17C0;
    f32 unknown_17C4;
    u8 unknown_17C8[0x8];
    f32 unknown_17D0;
    f32 unknown_17D4;
    f32 unknown_17D8;
    u8 unknown_17DC[0x70];
    f32 unknown_184C;
    u8 unknown_1850[0x1F0];
    f32 unknown_1A40;
    u8 unknown_1A44[0x9C];
    GateNode *nodes;
    u8 unknown_1AE4[0x214];
    u8 *unknown_1CF8;
    u8 unknown_1CFC[0x2FD];
    s8 unknown_1FF9;
} Actor;

typedef struct Tuning Tuning;
typedef struct Limits Limits;

typedef struct ActionState {
    u8 unknown_00[0x8];
    const Tuning *tuning;
    const Limits *limits;
    u8 unknown_10[0x7];
    s8 unknown_17;
    u8 unknown_18[0x4];
    s16 mode;
    s16 unknown_1E;
    s16 candidate;
    u8 unknown_22[0xA];
    f32 delay;
    f32 height_wait;
    u8 unknown_34[0x1C];
    f32 unknown_50;
    u8 unknown_54[0x50];
    s8 unknown_A4;
    u8 unknown_A5[0xF];
    s8 unknown_B4;
    u8 unknown_B5[0x3];
    s8 unknown_B8;
    u8 unknown_B9[7];
} ActionState;

struct Tuning {
    u8 unknown_00[0xD8];
    u8 unknown_D8;
    u8 unknown_D9[0x13];
    u8 unknown_EC;
    u8 unknown_ED;
    u8 unknown_EE;
    u8 unknown_EF;
    u16 unknown_F0;
    u16 unknown_F2;
    u16 unknown_F4;
    u16 unknown_F6;
    u16 unknown_F8;
    u16 unknown_FA;
    u16 unknown_FC;
    u16 unknown_FE;
    u16 unknown_100;
    u8 unknown_102[0x34];
    u16 unknown_136;
};

struct Limits {
    s16 near_range;
    s16 middle_range;
    u8 unknown_04[0x4];
    s8 unknown_08;
    s8 unknown_09;
    s8 unknown_0A;
};

typedef struct Options {
    s32 flags;
    u16 chance;
    u16 unknown_06;
    s16 minimum_range;
    s16 maximum_range;
    u8 unknown_0C;
    u8 unknown_0D;
    u16 unknown_0E;
    u16 unknown_10;
    u16 unknown_12;
    u16 unknown_14;
    u16 unknown_16;
    u8 unknown_18[0x2];
    u8 height_range;
} Options;

struct ActionOption {
    u8 unknown_00[4];
    s16 minimum, maximum;
    s32 flags;
    u8 unknown_0C[4];
    s16 selector;
    u8 unknown_12[0xE];
    Options tuning;
};

typedef struct World {
    u8 unknown_00[0x7E2];
    s16 unknown_7E2;
    u8 unknown_7E4[0x4C];

    union {
        u8 raw[0x2030];
        Actor actor;
    } actors[4];

    u8 unknown_88F0[0x40];
    f32 unknown_8930;
} World;

static inline s32 scale_action_weight(s32 weight, u16 scale)
{
    return (s32)((u32)weight * (u32)scale) >> 8;
}

static inline s32 choose_action_weight(const u16 *slots, s32 roll)
{
    s32 index = -1;
    do {
        ++index;
        roll -= slots[(u32)index];
    } while (roll >= 0);
    return index;
}

extern World *g_render_data_base;
extern ActionState D_00541920[];

/* Chooses the next action of a computer-controlled character: a weight for every possible action, then a
 * random pick. */
s32 func_002343B0(u8 *data)
{
    s32 flags;
    f32 delay;
    s32 maximum_range;
    const ActionState *opponent_state;
    f32 delay_left;
    const Limits *limits;
    s32 motion_class;
    const Limits *opponent_limits;
    u8 bonus;
    u8 energy_level;
    s32 is_facing;
    s32 opponent_motion;
    s32 is_guarded;
    s32 is_charging;
    f32 delay_now;
    s32 total;
    s32 small_count;
    s32 index;
    s32 selector;
    s32 selector_result;
    s32 selector_cost;
    ActionRuntime *opponent_action;
    u32 threshold;
    s32 offset;
    u16 *weight_out;
    s32 chance;
    GateNode *node;
    ActionRequest *request = (ActionRequest *)data;
    f32 chosen_range;
    ActionRuntime *action;
    Actor *self;
    f32 height_gap;
    f32 height_wait;
    ActionOption *chosen_option;
    ActionOption *option;
    f32 range;
    f32 range_again;
    u8 *metadata;
    f32 energy_cost;
    f32 energy_cost_again;
    Actor *opponent;
    s32 range_bonus;
    f32 node_time;
    f32 energy_low;
    f32 energy_high;
    s32 animation;
    f32 energy_left;
    f32 energy;
    s16 *candidates;
    s16 motion;
    s32 special_choice;
    f32 distance;
    s16 minimum;
    s16 mode;
    s16 option_count;
    s32 largest_minimum;
    s32 number;
    s32 candidate;
    s32 result;
    ActionState *state;
    s32 *action_flags;
    s32 product;
    s32 spare_time;
    s32 candidate_count;
    s32 base;
    f32 earliest;
    s32 weight;
    s32 limit_result;
    f32 height_limit;
    s16 opponent_motion_raw;
    s32 choice;
    s32 first_kind_count;
    u16 weights[38];
    s32 slot;
    s32 other_count;
    s32 step;
    World *world;
    u32 random_delay;
    s32 mode_mask;
    u32 roll;
    u8 height_range;
    f32 energy_needed;
    s32 scale;
    u8 chosen_height;
    u8 action_scale;
    u32 action_chance;
    s32 motion_chance;
    Options *options;
    Options *chosen;
    s16 all_count;
    s32 node_flags;
    const Tuning *tuning;

    world = g_render_data_base;
    self = &world->actors[request->runtime_slot].actor;
    opponent = self->opponent;
    state = &D_00541920[self->player];
    tuning = state->tuning;
    opponent_state = &D_00541920[opponent->player];
    limits = state->limits;
    opponent_limits = opponent_state->limits;
    is_facing = is_phase_in_window_centered_at_180(opponent->unknown_17AC, 180.0f);
    if (state->mode == 5) {
        delay_left = state->delay;
        if (delay_left > 0.0f || state->height_wait > 0.0f) {
            if (delay_left > 0.0f) {
                {
                    state->delay -= world->unknown_8930;
                    delay_now = state->delay;
                }
                if (delay_now > 0.0f)
                    return -1;
                result = state->candidate;
                state->delay = 0.0f;
            }
            height_wait = state->height_wait;
            if (height_wait > 0.0f) {
                height_gap = opponent->height - self->height;
                if (is_facing != 0)
                    height_wait += opponent_limits->unknown_0A / 16.0f;
                else
                    height_wait += opponent_limits->unknown_09 / 16.0f;
                height_wait -= opponent->unknown_D4 * D_00427A38;
                if (height_gap > height_wait)
                    return -1;
                result = state->candidate;
                state->height_wait = 0.0f;
            }
            result = request->candidate_indices[result];
            if (result < 0 || (result >= request->eligible_count))
                result = -2;
            return result;
        }
    }
    distance = measure_maximum_context_planar_distance(0);
    opponent_motion_raw = opponent->motion;
    opponent_motion = opponent_motion_raw;
    motion_class = D_00408900[opponent_motion_raw];
    if (request->alternate_mode == 0) {
        motion = self->motion;
        if (motion == 0x19 || motion == 0x1A)
            if ((distance < limits->near_range) && state->mode != 7) {
                action = opponent->action;
                if (action != NULL) {
                    action_chance = action->chance;
                    if (action_chance == 0) {
                        if (action->subtype != 0)
                            action_chance = 50;
                        else
                            action_chance = 100;
                    }
                    action_scale = tuning->unknown_D8;
                    threshold = (((s32)(action_chance * action_scale)) / 100);
                    if (evaluate_resource_action_limits(opponent, &limit_result) != 0) {
                        if ((advance_pseudorandom_state(0x20) / 10 % 100) < threshold)
                            state->mode = 5;
                        else
                            state->mode = 7;
                        goto mode_chosen;
                    }
                    return -1;
                }
            }

    mode_chosen:
        mode = state->mode;

        if (mode != 5 && mode != 6)
            return -2;
        goto allowed;
    }
    all_count = request->option_count;
    largest_minimum = 0;
    for (number = 0; number < all_count; number++) {
        minimum = request->all_options[number]->minimum;
        if (largest_minimum < minimum)
            largest_minimum = minimum;
    }

    if (largest_minimum > (s32)self->unknown_C58)
        return -1;
    switch (motion_class) {
    case 5:
        motion_chance = tuning->unknown_ED;
        break;

    case 6:
        motion_chance = tuning->unknown_EE;
        break;

    default:
        motion_chance = tuning->unknown_EC;
        break;
    }

    if ((advance_pseudorandom_state(0x20) / 10 % 100) >= motion_chance)
        return -2;
allowed:
    if (request->alternate_mode == 0) {
        special_choice = func_00232EC0(data);
        if (special_choice != -2)
            return special_choice;
    }

    if (self->motion == 9)
        distance -= 20.0f;
    if (opponent_motion == 9)
        distance -= 20.0f;
    if (distance < 0.0f)
        distance = 0.0f;
    is_guarded = 0;
    if (opponent_motion == 0x10 || is_facing != 0)
        is_guarded = 1;
    if (opponent_motion == 0xF && ((opponent_action = opponent->action) != NULL))
        action_flags = &opponent_action->flags;
    else
        action_flags = NULL;
    is_charging = 0;
    if (((evaluate_resource_action_limits(opponent, NULL) == 0) && action_flags != NULL) &&
        ((*action_flags & 0x14) == 0x14)) {
        is_charging = 1;
    }
    state->unknown_B4 = 0;
    state->unknown_B8 = 0;
    total = 0;
    small_count = 0;
    range_bonus = tuning->unknown_136 >> 5;
    index = 0;
    if (index < request->eligible_count) {
        offset = 0;
        weight_out = weights;
        do {
            option = *(ActionOption **)((u8 *)request->eligible_options + offset);
            flags = option->tuning.flags;
            options = &option->tuning;
            chance = option->tuning.chance;
            scale = 0x100;
            if (option->flags & 0x800)
                state->unknown_B4 = 1;
            if (options->flags & 0x1000)
                state->unknown_B8 = 1;
            selector = 0;
            selector_result = 0;
            selector_cost = 0;
            if (option->flags & 2) {
                selector = option->selector;
                selector_result = evaluate_character_resource_selector((u8 *)self, selector);
                metadata = (&*g_character_action_metadata_records) + (selector * 0x28);
                if (M2C_FIELD(metadata, u8 *, 0xB) & 2)
                    selector_cost = M2C_FIELD(metadata, u8 *, 0xF) * 100;
            }
            maximum_range = options->maximum_range + range_bonus;
            if (opponent_motion == 0x10)
                maximum_range += opponent_limits->unknown_08;
            else if (is_facing != 0)
                maximum_range += 15.0f;
            if (distance < options->minimum_range || distance > maximum_range)
                if (!(flags & 4) || opponent->unknown_184C <= 0.0f) {
                    chance = 0;
                    goto range_done;
                }
            {
                if (motion_class == 7) {
                    if (!(flags & 4) || opponent->unknown_184C <= 0.0f) {
                        {
                            s32 scaled = (options->unknown_06 - 0x100) * tuning->unknown_100;
                            scale = (scaled >> 8) + 0x100;
                        }
                    }
                    step = state->unknown_17;
                    if (step > 0xF)
                        step = 0xF;
                    product = scale * chance;
                    if (product >= D_00408960[step]) {
                        base = product >> 8;
                        if (!(options->flags & 0xA0)) {
                            chance = base * 4;
                        } else {
                            chance = base;
                            chance >>= 2;
                        }
                    }
                }
                scale = 0x100;
                if (self->unknown_1A40 > 0.0f)
                    energy = self->unknown_17D8;
                else
                    energy = self->unknown_17D4;
                energy_level = options->unknown_0D;
                energy_needed = energy_level;
                if (energy < ((1000.0f * energy_needed) / 16.0f)) {
                    scale = scale_action_weight(scale, options->unknown_0E);
                } else if (flags & 0x08000000) {
                    option_count = request->option_count;
                    for (slot = 0; slot < option_count; slot++)
                        if (index == request->candidate_indices[slot])
                            break;

                    if (!(request->candidate_flags[slot] & 2))
                        scale = scale_action_weight(scale, options->unknown_0E);
                }
                if (motion_class == 5)
                    scale = scale_action_weight(scale, options->unknown_10);
                if (motion_class == 2 || motion_class == 4)
                    scale = scale_action_weight(scale, options->unknown_12);
                if (is_guarded != 0)
                    scale = scale_action_weight(scale, options->unknown_14);
                if (opponent->unknown_1FF9 == 0 && opponent_motion != 0x10) {
                    animation = opponent->animation;
                    switch (animation) {
                    case 1:
                    case 2:
                    case 6:
                    case 9:
                    case 0xA:
                    case 0x2A:
                    case 0x2B:
                    case 0x40:
                    case 0x55:
                    case 0x59:
                        scale = scale_action_weight(scale, options->unknown_16);
                        break;

                    default:
                        break;
                    }
                }
                if ((flags & 0x40) && ((s16)(s32)world->unknown_7E2 == 2))
                    scale = (scale * 3) >> 1;
                if ((flags & 0x80000000) && (self->unknown_17C0 > opponent->unknown_17C0))
                    scale = 0;
                if ((flags & 4) && is_charging != 0)
                    scale = 0;
            }

        range_done:
            if (opponent_motion == 0x10) {
                height_range = options->height_range;
                range = height_range;
                if (range != 0.0f) {
                    range_again = height_range;
                    height_limit = 0.1f * range_again;
                    {
                        f32 height_gap = opponent->height - self->height;
                        if (is_facing != 0)
                            height_limit += opponent_limits->unknown_0A / 16.0f;
                        else
                            height_limit += opponent_limits->unknown_09 / 16.0f;
                        height_limit -= opponent->unknown_D4 * D_00427A38;
                        if (height_gap < height_limit)
                            scale = 0;
                    }
                }
            }

            if ((flags & 2) && request->alternate_mode == 0) {
                if (distance < limits->near_range)
                    chance = 0;
                else if (distance < limits->middle_range)
                    scale = scale_action_weight(scale, tuning->unknown_F0);
                else if ((self->unknown_17C0 - opponent->unknown_17C0) > (0.5f * self->unknown_17C4))
                    scale = scale_action_weight(scale, tuning->unknown_F4);
                else
                    scale = scale_action_weight(scale, tuning->unknown_F2);
            }
            if (flags & 1) {
                if (is_character_pair_motion_action_ready((u8 *)opponent) == 0) {
                    chance = 0;
                } else if (lookup_animation_hyper_mode_mask() & 0x100) {
                    chance = 0;
                } else {
                    if (distance < options->minimum_range || distance > (options->maximum_range - 5))
                        chance = 0;
                    if (opponent->unknown_184C > 0.0f)
                        scale = scale_action_weight(scale, tuning->unknown_F6);
                    if (opponent_motion == 1)
                        scale = scale_action_weight(scale, tuning->unknown_F8);
                    if (state->mode == 6)
                        scale = scale_action_weight(scale, tuning->unknown_FA);
                    if (opponent_state->unknown_50 >= 60.0f)
                        scale = scale_action_weight(scale, tuning->unknown_FC);
                    if (state->unknown_A4 <= 0 && opponent_state->unknown_A4 > 0)
                        scale = (scale * 3) >> 1;
                }
            }
            if (flags & 0x800) {
                if (self->unknown_1A40 > 0.0f)
                    energy_low = self->unknown_17D8;
                else
                    energy_low = self->unknown_17D4;
                if (*self->unknown_BB0 != 0 && count_character_animation_selector_matches(NULL, 0x1B) > 0) {
                    energy_cost = 0.0f;
                } else {
                    energy_cost = *(const s8 *)(self->unknown_1CF8 + self->unknown_BA4 * 0x14 + 0xDD) * 1000;
                }
                if (energy_low <= (0.5f * energy_cost))
                    chance = 0;
                if (self->unknown_1A40 > 0.0f)
                    energy_high = self->unknown_17D8;
                else
                    energy_high = self->unknown_17D4;
                if (*self->unknown_BB0 != 0 && count_character_animation_selector_matches(NULL, 0x1B) > 0) {
                    energy_cost_again = 0.0f;
                } else {
                    energy_cost_again =
                        *(const s8 *)(self->unknown_1CF8 + self->unknown_BA4 * 0x14 + 0xDD) * 1000;
                }
                if (energy_high >= (1000.0f + energy_cost_again))
                    scale = scale * 4;
            }
            if (flags & 8)
                scale = scale * 16;
            if (flags & 0x20) {
                bonus = tuning->unknown_EF;
                if (bonus != 0)
                    scale = scale * (bonus + 10) / 10;
            }
            if (func_001D88E0((u8 *)opponent) != 0) {
                if (flags & 0x140)
                    scale = scale * 16;
                else
                    scale = scale >> 2;
            }
            if (flags & 0x700)
                scale = (scale * 3) >> 1;
            if (flags & 0x60001000) {
                scale = scale * 16;
            } else if (selector != 0) {
                if (option->flags & 0x4000) {
                    scale = scale * 2;
                } else {
                    if (self->unknown_1A40 > 0.0f)
                        energy_left = self->unknown_17D8;
                    else
                        energy_left = self->unknown_17D4;
                    if ((energy_left - (selector_cost + get_fixed_character_motion_duration(self))) < 0.0f)
                        scale = scale >> 2;
                }
            }
            if (flags & 0x10000000) {
                node = self->nodes;
                if (node != NULL) {
                    other_count = first_kind_count = 0;
                    earliest = 10000.0f;
                    do {
                        node_flags = node->flags;
                        if (node_flags & 2) {
                            other_count = first_kind_count = 0;
                            break;
                        }
                        if (!(node_flags & 1)) {
                            if (node->kind == 1)
                                ++first_kind_count;
                            else
                                ++other_count;
                            node_time = node->time;
                            if (earliest > node_time)
                                earliest = node_time;
                        }
                        node = node->next;
                    } while (node != NULL);
                    if (other_count + first_kind_count <= 0 || (other_count > 0 && selector_result < 2) ||
                        earliest >= 15.0f)
                        scale = scale >> 2;
                    else
                        scale = scale << 4;
                }
            }
            mode_mask = lookup_animation_hyper_mode_mask();
            if (mode_mask & 0x1000) {
                if (options->flags & 4)
                    chance = scale = 0x100;
                else
                    chance = scale = 0;
            }
            if (mode_mask & 0x4000) {
                if ((options->flags & 0x14) == 0x14 && !(option->flags & 0x4000))
                    chance = scale = 0x100;
                else
                    chance = scale = 0;
            }
            if ((mode_mask & 0x100) && (options->flags & 1))
                chance = 0;
            weight = (chance * scale) >> 8;
            if (chance != 0)
                weight = (((s32)((weight - 0x100) * tuning->unknown_FE)) >> 8) + 0x100;
            *weight_out = (u16)((weight * 100) >> 8);
            total += *weight_out;
            if (small_count >= 0) {
                if (weight >= 0x100)
                    small_count = -1;
                else if (weight != 0)
                    ++small_count;
            }
            offset += 4;
            ++weight_out;
            ++index;
        } while (index < request->eligible_count);
    }
    if (total != 0) {
        if (small_count > 0 && ((total / small_count) < 100)) {
            weights[index] = small_count * 10;
            total += weights[index];
        }
        roll = (advance_pseudorandom_state(0x20) / 10) % total;
        choice = choose_action_weight(weights, roll);
        state->delay = 0.0f;
        state->height_wait = 0.0f;
        if (choice == index) {
            choice = -2;
        } else {
            chosen_option = request->eligible_options[choice];
            chosen = &chosen_option->tuning;
            if (opponent_motion == 0x10) {
                chosen_height = chosen->height_range;
                chosen_range = chosen_height;
                state->height_wait = 0.1f * chosen_range;
                state->unknown_1E = 2;
            } else if (opponent_motion <= 0xF || opponent_motion == 0x13 || opponent_motion == 0x1A ||
                       chosen->chance < 0x80) {
                spare_time = chosen_option->maximum - (s32)self->unknown_C58;
                if (spare_time > 0) {
                    random_delay = (advance_pseudorandom_state(0x20) / 10) % spare_time;
                    delay = random_delay;
                    state->delay = delay;
                    if (delay < 15.0f)
                        state->delay = 0.0f;
                } else {
                    state->delay = 0.0f;
                }
            }
        }
    } else {
        state->delay = 0.0f;
        state->height_wait = 0.0f;
        choice = -2;
    }
    if ((choice != -2) && (choice != -1)) {
        state->mode = 5;
        candidate_count = request->option_count;
        candidate = 0;
        if (candidate < candidate_count) {
            candidates = request->candidate_indices;
            do {
                if (choice == *candidates) {
                    state->candidate = candidate;
                    break;
                }
                candidate += 1;
                ++candidates;
            } while (candidate < candidate_count);
        }
        if (state->delay > 0.0f || state->height_wait > 0.0f) {
            state->delay = 0.0f;
            choice = -1;
        }
    }
    return choice;
}
