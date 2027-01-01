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
    u8 unknown_0000[0x1350];
    s32 side;
    struct Character *opponent;
    u8 unknown_1358[8];
    Action action;
    u8 unknown_1550[0x250];
    Move *move;
    u8 unknown_17A4[0x30];
    f32 far_distance;
    f32 near_distance;
    u8 unknown_17DC[0x264];
    f32 height;
} Character;

typedef struct Settings {
    u8 unknown_000[0x128];
    u16 rate;
} Settings;

typedef struct Entry {
    u8 unknown_00[8];
    Settings *settings;
    u8 unknown_0C[0x10];
    s16 kind;
    u8 unknown_1E[0x97];
    s8 level;
    u8 unknown_B6[8];
    s16 delay;
} Entry;

extern Entry D_00541920[];
extern u32 advance_pseudorandom_state(s32);

static inline s32 get_kind(void *data)
{
    Entry *entry = data;
    return entry->kind;
}

extern s32 passes_character_render_state_gate(void *);

/* Rolls whether a character reacts to the opponent's move. The chance depends on the level, the move, the
 * distance and the delay. */
s32 roll_linked_character_animation_gate(Character *character)
{

    s32 is_ready;
    u32 rate;
    void *opponent;
    Entry *entry;
    Action *action;
    Move *move;
    s32 level;
    s32 scale;
    s32 *flags;
    s32 result = 0;
    flags = NULL;
    action = NULL;
    move = NULL;
    scale = 256;
    opponent = character->opponent;
    entry = &D_00541920[character->side];
    level = entry->level;
    rate = entry->settings->rate;
    is_ready = (!passes_character_render_state_gate(character) || get_kind(entry) != 1) ? 1 : 0;
    if (((Character *)opponent)->move) {
        move = ((Character *)opponent)->move;
        flags = &move->flags;
        action = &((Character *)opponent)->action;
    }
    if (move != NULL) {
        if (*flags & 0x100)
            is_ready = 1;
        if (*flags & 0x40) {
            if (level)
                scale <<= 2;
            else
                scale = 0x180;
        } else if (move->power <= 0)
            scale = 0x180;
        else if (action->number == action->step->number)
            scale >>= 1;
    }
    if (is_ready)
        scale <<= level + 1;
    else if (entry->kind == 1) {
        f32 distance;
        if (character->height > 0.0f)
            distance = character->near_distance;
        else
            distance = character->far_distance;
        if (distance < 1000.0f)
            scale = 0;
        if (distance < 2000.0f)
            scale >>= 4;
    }
    if (entry->delay > 0)
        scale >>= 2;
    scale = ((s32)(rate * scale) >> 8) * 100 >> 8;
    if (advance_pseudorandom_state(32) / 10 % 100 < scale)
        result = 1;
    return result;
}
