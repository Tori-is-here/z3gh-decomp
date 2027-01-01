#include "m2c_prelude.h"

typedef struct Move {
    u8 unknown_00[0xE];
    s16 power;
    u8 unknown_10[0x10];
    s32 flags;
} Move;

typedef struct Step {
    u8 unknown_00[8];
    void *number;
} Step;

typedef struct Action {
    u8 unknown_000[0x1E4];
    Step *step;
    u8 unknown_1E8[4];
    void *number;
} Action;

typedef struct Character {
    u8 unknown_0000[0xCAC];
    s16 state;
    u8 unknown_0CAE[2];
    s16 phase;
    u8 unknown_0CB2[0x69E];
    s32 side;
    struct Character *opponent;
    u8 unknown_1358[8];
    Action action;
    u8 unknown_1550[0x250];
    Move *move;
    u8 unknown_17A4[8];
    s32 difference;
    u8 unknown_17B0[0x10];
    f32 distance;
    u8 unknown_17C4[0x855];
    s8 is_charging;
} Character;

typedef struct Settings {
    u8 unknown_000[0x12A];
    u16 guard_rate;
} Settings;

typedef struct Entry {
    u8 unknown_00[8];
    Settings *settings;
    u8 unknown_0C[0x10];
    s16 kind;
    u8 unknown_1E[0x86];
    s8 rank;
    u8 unknown_A5[6];
    s8 guard;
    f32 timer;
    u8 unknown_B0[5];
    s8 level;
    u8 unknown_B6[8];
    s16 delay;
} Entry;

extern u8 D_00541920[];
extern u32 advance_pseudorandom_state(s32);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern s32 passes_character_render_state_gate(void *);

static inline s32 max(s32 a, s32 b)
{
    return a > b ? a : b;
}

/* Rolls whether a character starts a guard animation of the given kind. The chance depends on the level, the
 * rank, the distance, the opponent's move and the delay. */
s32 roll_character_animation_mode_gate(Character *character, s32 kind)
{
    Entry *table;
    Move *move;
    Entry *other;
    s32 *flags;
    Character *opponent;
    s32 result;
    Entry *entry;
    s32 scale;
    Action *action;
    s32 base;
    s32 level;
    s32 is_strong;
    s32 is_ready;
    table = (Entry *)D_00541920;
    flags = NULL;
    scale = 0x10000;
    opponent = character->opponent;
    other = &table[opponent->side];
    move = NULL;
    entry = &table[character->side];
    base = entry->settings->guard_rate;
    level = entry->level;
    action = NULL;
    result = 0;
    is_ready = !passes_character_render_state_gate(character) || entry->kind != 1;
    is_strong = 0;
    if (character->state == 25 || character->state == 16)
        is_strong = is_ready = 1;
    if (entry->timer >= 0.0f) {
        entry->timer = -1.0f;
        return 1;
    }
    if (opponent->move) {
        move = opponent->move;
        action = &opponent->action;
        flags = &move->flags;
        if (*flags & 0x200)
            is_strong = 1;
        if (*flags & 0x100)
            is_ready = 1;
    }
    if (entry->rank <= other->rank)
        scale >>= 1;
    if (is_phase_in_window_centered_at_180(character->difference, 180.0f))
        scale <<= 1;
    if (kind != 0) {
        switch (kind) {
        case 1:
            if (entry->kind == 1)
                base = 0;
            is_strong = 1;
            break;
        case 2: {
            scale <<= max((1000 - (s32)character->distance) / 333, 0);
            is_ready = 1;
            is_strong = 1;
        } break;
        }
    }
    if (is_ready) {
        scale <<= level + 1;
    }
    if (is_strong) {
        scale <<= level * 2 + 1;
    }
    if (kind == 0 && move != NULL) {
        if (*flags & 0x40) {
            if (character->state == 16)
                scale <<= 2;
            else
                scale = scale * 3 >> 1;
        } else if (action->number == action->step->number) {
            if (move->power > 0) {
                base = 0;
            } else {
                scale >>= 1;
            }
        } else {
            if (move->power > 0) {
                scale >>= 2;
            } else {
                scale >>= 1;
            }
        }
        if (character->state == 16 && character->phase >= 2)
            scale <<= 3;
    } else {
        if (opponent->is_charging)
            scale <<= 2;
    }
    if (entry->kind == 1 && !is_ready)
        scale >>= 4;
    if (entry->delay > 0)
        scale >>= 2;
    {
        u32 chance = ((base * scale >> 8) * 100) >> 16;
        if (chance > advance_pseudorandom_state(32) / 10 % 100) {
            result = 1;
            entry->guard = kind;
        }
    }
    return result;
}
