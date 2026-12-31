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
    u8 unknown_17B0[0x10];
    f32 length;
    u8 unknown_17C4[0x10];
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
    s16 count;
    s16 limit;
    u8 unknown_04[2];
    s8 index;
    u8 unknown_07[9];
    s16 *actions;
} Task;

extern s32 func_001C87B0(s32, s32);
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

static inline f32 get_maximum_distance(Actor *actor)
{
    f32 distance = get_distance(actor);
    if (actor->has_other_distance)
        distance = MAX(distance, get_other_distance(actor));
    return distance;
}

/* Reads the action script of a fighter while it moves. Returns the kind of movement, or 0 to stop. */
s32 evaluate_character_animation_rule_script(Actor *actor)
{
    Actor *opponent = actor->opponent;
    Record *record = &D_00541920[actor->index];
    Size *size = get_record(opponent->index)->size;

    const char *script;
    s32 result;
    s32 is_opponent_back;
    s32 is_back;
    const char *next;
    f32 minimum;

    result = -3;
    if (opponent->length <= 0.0f) {
        record->selected = -1;
        return 0;
    }
    script = record->script;
    is_opponent_back = is_phase_in_window_centered_at_180(opponent->phase, 180.0f);
    is_back = is_phase_in_window_centered_at_180(actor->phase, 180.0f);
    do {
        switch (*script) {
        case 'A':
            result = 0;
            break;
        case 'H':
            if (opponent->state != 16) {
                record->selected = -1;
                result = 0;
            } else {
                f32 height;
                f32 limit = parse_resource_decimal_float(script + 1, &next);
                if (limit < 0.0f) {
                    script = next;
                } else {
                    height = opponent->height - actor->height;
                    if (is_opponent_back)
                        limit += size->back_height / 16.0f;
                    else
                        limit += size->height / 16.0f;
                    if (!(height <= limit - opponent->scale * D_00427A38))
                        result = 2;
                    else
                        script = next;
                }
            }
            break;
        case 'D': {
            f32 maximum = parse_resource_decimal_float(script + 1, &next);
            f32 length;
            if (maximum < 0.0f) {
                record->selected = -1;
                result = 0;
                break;
            }
            maximum += size->radius;
            {
                f32 second;
                if (*next == '-') {
                    second = parse_resource_decimal_float(next + 1, (minimum = maximum, &next));
                    if (second < 0.0f) {
                        record->selected = -1;
                        result = 0;
                        break;
                    }
                } else {
                    second = maximum;
                }
                maximum = second;
            }
            length = measure_maximum_context_planar_distance(0);
            if (!(length <= 1.5f * maximum)) {
                record->selected = -1;
                result = 0;
            } else if (!(length <= maximum)) {
                result = 2;
            } else if (length < minimum) {
                record->selected = -1;
                result = 0;
            } else {
                script = next;
            }
            break;
        }
        case 'M': {
            s32 stance = parse_resource_decimal_float(script + 1, &next);
            if (stance < 0) {
                record->selected = -1;
                result = 0;
            } else if (stance != actor->stance) {
                record->selected = -1;
                result = 0;
            } else {
                script = next;
            }
            break;
        }
        case 'F': {
            f32 limit = parse_resource_decimal_float(script + 1, &next);
            if (limit < 0.0f) {
                record->selected = -1;
                result = 0;
            } else {
                s32 distance = get_maximum_distance(actor);
                if (!(1000.0f * limit <= distance)) {
                    record->selected = -1;
                    result = 0;
                } else {
                    script = next;
                }
            }
            break;
        }
        case 'S':
            switch (script[1]) {
            case 'L':
                result = 7;
                script += 2;
                break;
            case 'R':
                result = 8;
                script += 2;
                break;
            default:
                if (advance_pseudorandom_state(32) / 10 % 2)
                    result = 7;
                else
                    result = 8;
                script++;
                break;
            }
            record->script = script;
            break;
        case '#': {
            s32 is_valid;
            s32 is_active;
            script++;
            is_valid = -1;
            is_active = 1;
            do {
                switch (*script) {
                case 'G':
                    script++;
                    if (actor->is_guarding)
                        is_valid = 0;
                    break;
                case 'A':
                    script++;
                    if (!actor->is_guarding)
                        is_valid = 0;
                    break;
                case 'F':
                    script++;
                    if (is_back)
                        is_valid = 0;
                    break;
                case 'B':
                    script++;
                    if (!is_back)
                        is_valid = 0;
                    break;
                case '_':
                case '*':
                    is_active = 0;
                    break;
                default:
                    script++;
                    break;
                }
            } while (is_active);
            if (is_valid == 0) {
                record->selected = -1;
                result = 0;
            }
            break;
        }
        case '*': {
            s32 is_valid;
            s32 is_active;
            script++;
            is_valid = -1;
            is_active = 1;
            do {
                s32 command = *script;
                switch (command) {
                case 'N':
                case 'S':
                case 'G':
                case 'A':
                case 'D':
                case 'W':
                    if (is_valid != 1) {
                        if (D_00408980[opponent->state] == command)
                            is_valid = 1;
                        else
                            is_valid = 0;
                    }
                    script++;
                    break;
                case 'F':
                    script++;
                    if (is_opponent_back) {
                        record->selected = -1;
                        result = 0;
                    }
                    break;
                case 'B':
                    script++;
                    if (!is_opponent_back) {
                        record->selected = -1;
                        result = 0;
                    }
                    break;
                case '_':
                case '#':
                    is_active = 0;
                    break;
                default:
                    script++;
                    break;
                }
            } while (is_active);
            if (is_valid == 0) {
                record->selected = -1;
                result = 0;
            }
            break;
        }
        case '_':
            script++;
            break;
        case '\0':
            record->selected = -1;
            result = 0;
            break;
        default: {
            s32 delay = parse_resource_decimal_float(script, &next);
            if (delay < 0)
                script++;
            else if (!(delay <= record->delay))
                result = 2;
            else
                script = next;
            break;
        }
        }
    } while (result == -3);
    return result;
}
