#include "m2c_prelude.h"

typedef struct Actor Actor;

struct Actor {
    u8 unknown_000[0xD4];
    f32 scale;
    u8 unknown_0D8[0x57C];
    f32 height;
    u8 unknown_658[0x54C];
    s32 stance;
    u8 unknown_BA8[0x104];
    s16 state;
    u8 unknown_CAE[0x6A2];
    s32 index;
    Actor *opponent;
    u8 unknown_1358[0x454];
    s32 phase;
    u8 unknown_17B0[0x24];
    f32 distance;
    f32 locked_distance;
    u8 unknown_17DC[8];
    f32 other_distance;
    u8 unknown_17E8[0x258];
    f32 lock_time;
    u8 unknown_1A44[0x5B5];
    s8 is_guarding;
    u8 unknown_1FFA[0x16];
    s8 has_other_distance;
    u8 unknown_2011[0x1F];
};

typedef struct {
    u8 unknown_000[0x830];
    Actor actors[2];
} Render;

typedef struct {
    u8 id;
    u8 weights[3];
    const char *script;
} Candidate;

typedef struct {
    u8 unknown_00[0x102];
    u8 first;
    u8 last;
    u8 chance;
    u8 back_chance;
    u8 down_chance;
    u8 limit_chance;
} Settings;

typedef struct {
    u8 unknown_00[8];
    s8 radius;
    s8 height;
    s8 back_height;
} Size;

typedef struct {
    u8 unknown_00[8];
    Settings *settings;
    Size *size;
    Candidate *candidates;
    u8 unknown_14[0x2E];
    s8 selected;
    const char *script;
    f32 time;
    f32 delay;
    u8 unknown_50[0x70];
} Record;

typedef struct {
    u8 unknown_00[6];
    s8 index;
} Task;

extern s32 func_001C87B0(s32, s32);
extern s32 advance_character_resource_action_script(Task *);
extern u32 advance_pseudorandom_state(s32);
extern void *allocate_16byte_aligned_block(s32);
extern s32 evaluate_resource_action_limits(Actor *, s32);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern f32 measure_maximum_context_planar_distance(s32);
extern f32 parse_resource_decimal_float(const char *, const char **);
extern s8 D_00408900[];
extern s8 D_00408980[];
extern f32 D_00427A38;
extern Render *g_render_data_base;
extern Record D_00541920[];

#define MAX(a, b) ((a) > (b) ? (a) : (b))

static inline f32 get_distance(Actor *actor)
{
    return actor->lock_time > 0.0f ? actor->locked_distance : actor->distance;
}

static inline f32 get_other_distance(Actor *actor)
{
    return actor->lock_time > 0.0f ? actor->locked_distance : actor->other_distance;
}

static inline Record *get_record(s32 index)
{
    return &D_00541920[index];
}

static inline s32 is_digit(s32 letter)
{
    return letter >= '0' && letter <= '9';
}

/* Chooses by weight and chance one of the action scripts whose conditions hold, and starts it. */
s32 func_00232EC0(Task *task)
{
    Actor *actor = &g_render_data_base->actors[task->index];
    Actor *opponent = actor->opponent;
    Record *record = get_record(actor->index);
    Settings *settings = record->settings;
    Size *size = record->size;
    Candidate *candidates = record->candidates;
    Size *opponent_size = get_record(opponent->index)->size;
    s32 state;
    s32 is_opponent_back;
    s32 is_back;
    s32 kind;
    s32 letter;
    Candidate *chosen;
    s32 value;
    s32 index;
    u32 chance;
    f32 distance;
    s32 count;
    s32 *weights;
    s32 *weight;
    Candidate *candidate;
    s32 first;
    s32 last;
    s32 total;
    const char *script;

    if (candidates == 0 || candidates->id == 0)
        return -2;
    state = opponent->state;
    chance = settings->chance;
    is_opponent_back = is_phase_in_window_centered_at_180(opponent->phase, 180.0f);
    is_back = is_phase_in_window_centered_at_180(actor->phase, 180.0f);
    kind = 0;
    distance = get_distance(actor);
    if (actor->has_other_distance)
        distance = MAX(distance, get_other_distance(actor));
    if (state == 16) {
        chance = settings->down_chance;
    } else if (is_opponent_back) {
        chance = settings->back_chance;
        kind = 1;
    } else if (D_00408900[state] == 7 && evaluate_resource_action_limits(opponent, 0)) {
        chance = settings->limit_chance;
        kind = 2;
    }
    if (advance_pseudorandom_state(32) / 10 % 100 >= chance)
        return -2;
    for (count = 0; candidates->id; count++)
        candidates++;
    weights = allocate_16byte_aligned_block(count * 4);
    candidate = record->candidates;
    weight = weights;
    first = settings->first;
    last = settings->last;
    total = 0;
    while (candidate->id) {
        *weight = 0;
        if (candidate->id >= first && candidate->id <= last) {
            u32 share = candidate->weights[kind];
            const char *next;
            const char *script = candidate->script;
            while (*script != 'A' && share != 0) {
                switch (*script) {
                case '#': {
                    s32 is_active;
                    script++;
                    is_active = 1;
                    while (is_active) {
                        switch (*script) {
                        case 'G':
                            script++;
                            if (actor->is_guarding)
                                share = 0;
                            break;
                        case 'A':
                            script++;
                            if (!actor->is_guarding)
                                share = 0;
                            break;
                        case 'F':
                            script++;
                            if (is_back)
                                share = 0;
                            break;
                        case 'B':
                            script++;
                            if (!is_back)
                                share = 0;
                            break;
                        case '_':
                        case '*':
                            is_active = 0;
                            break;
                        default:
                            script++;
                            break;
                        }
                    }
                    break;
                }
                case '*': {
                    s32 result;
                    s32 is_active;
                    script++;
                    result = -1;
                    is_active = 1;
                    while (is_active) {
                        s32 command = *script;
                        switch (command) {
                        case 'N':
                            if (kind == 2) {
                                script++;
                                result = 1;
                                break;
                            }
                        case 'S':
                        case 'G':
                        case 'A':
                        case 'D':
                        case 'W':
                            if (result != 1) {
                                if (D_00408980[state] == command)
                                    result = 1;
                                else
                                    result = 0;
                            }
                            script++;
                            break;
                        case 'F':
                            script++;
                            if (is_opponent_back)
                                share = 0;
                            break;
                        case 'B':
                            script++;
                            if (!is_opponent_back)
                                share = 0;
                            break;
                        case '_':
                        case '#':
                            is_active = 0;
                            break;
                        default:
                            script++;
                            break;
                        }
                    }
                    if (result == 0)
                        share = 0;
                    break;
                }
                case 'M': {
                    s32 is_found;
                    script++;
                    is_found = 0;
                    while (1) {
                        s32 digit = *script;
                        if (digit < '0')
                            break;
                        if (digit > '9')
                            break;
                        script++;
                        if (actor->stance == digit - '0')
                            is_found = 1;
                    }
                    if (is_found == 0)
                        share = 0;
                    break;
                }
                case 'F': {
                    f32 minimum = 0.0f;
                    f32 maximum = 7000.0f;
                    script++;
                    if (*script != '-') {
                        minimum = 1000.0f * parse_resource_decimal_float(script, &next);
                        script = next;
                    }
                    if (*script != '-') {
                        f32 limit = 1000.0f * parse_resource_decimal_float(script + 1, &next);
                        if (!(limit < 0.0f))
                            maximum = limit;
                        script = next;
                    }
                    if (!(minimum <= distance) || maximum < distance)
                        share = 0;
                    break;
                }
                case 'D': {
                    f32 minimum = 0.0f;
                    f32 maximum = opponent_size->radius + parse_resource_decimal_float(script + 1, &next);
                    f32 length;
                    maximum = *next == '-'
                                  ? (minimum = maximum,
                                     opponent_size->radius + parse_resource_decimal_float(next + 1, &next))
                                  : maximum;
                    length = measure_maximum_context_planar_distance(0);
                    if (length < minimum || !(length <= maximum))
                        share = 0;
                    script = next;
                    break;
                }
                case 'H':
                    if (state == 16) {
                        f32 height;
                        f32 limit = parse_resource_decimal_float(script + 1, &next);
                        script = next;
                        height = opponent->height - actor->height;
                        if (is_opponent_back)
                            limit = limit + size->back_height / 16.0f;
                        else
                            limit += size->height / 16.0f;
                        if (height < limit - opponent->scale * D_00427A38)
                            share = 0;
                    } else {
                        share = 0;
                    }
                    break;
                case 'S': {
                    s32 id = parse_resource_decimal_float(script + 1, &next);
                    script = next;
                    if (func_001C87B0(actor->index, id) == 0)
                        share = 0;
                    break;
                }
                case '_':
                default:
                    script++;
                    break;
                }
            }
            *weight = share;
            total += share;
        }
        candidate++;
        weight++;
    }
    if (total == 0)
        return -2;
    value = advance_pseudorandom_state(32) / 10 % total;
    chosen = record->candidates;
    index = 0;
    while (1) {
        value -= *weights;
        if (value < 0)
            break;
        chosen++;
        index++;
        weights++;
    }
    script = chosen->script;
    letter = *script;
    if (letter == '#') {
        script++;
        while ((letter = *script) != '*' && letter != '_')
            script++;
    }
    if (letter == '*') {
        script++;
        while (*script != '_')
            script++;
        script++;
    }
    while (*script != 'D')
        script++;
    record->selected = index;
    record->script = script;
    record->delay = 0.0f;
    record->time = 0.0f;
    return advance_character_resource_action_script(task);
}
