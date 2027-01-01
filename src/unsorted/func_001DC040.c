#include "m2c_prelude.h"

typedef struct Info {
    s32 index;
    u16 flags;
} Info;

typedef struct Command {
    s32 unknown_00;
    Info info;
} Command;

typedef struct Node {
    u8 unknown_00[0x20];
    Command *command;
    u8 unknown_24[8];
    struct Node *next;
} Node;

typedef struct Record {
    u8 unknown_00[4];
    s16 type;
    u8 unknown_06[0x7A];
} Record;

typedef struct Metadata {
    u8 unknown_00[0x1C];
    Record *records;
} Metadata;

typedef struct MotionState {
    u8 unknown_000[0x1A0];
    Node *first;
    Metadata *metadata;
    u8 unknown_1A8;
    s8 active;
    u8 unknown_1AA[3];
    s8 selector;
    u8 unknown_1AE[0x9A];
    s32 threshold;
} MotionState;

typedef struct Character {
    u8 unknown_0000[0x920];
    u8 motion[0x284];
    s32 level;
    u8 unknown_0BA8[8];
    s16 *buttons;
    u8 unknown_0BB4[0xA4];
    f32 time;
    u8 unknown_0C5C[0x50];
    s16 action;
    s16 previous_action;
    u8 unknown_0CB0[2];
    u16 flags;
    u8 unknown_0CB4[0x6F0];
    s16 opponent_action;
    u8 unknown_13A6[0xA];
    s32 combo;
    u8 unknown_13B4[0x3C4];
    f32 distance;
    u8 unknown_177C[0x58];
    f32 idle_time;
    f32 charge_time;
    u8 unknown_17DC[0x264];
    f32 charge;
    u8 unknown_1A44[0x2B4];
    u8 *settings;
    u8 unknown_1CFC[0x2D0];
    s8 can_guard;
    s8 can_counter;
    u8 unknown_1FCE[0x2A];
    s8 is_active;
    u8 unknown_1FF9[0x17];
    s8 is_far;
} Character;

extern s32 count_character_animation_selector_matches(s32, s32);
extern s32 func_001E9A00(Character *);

/* Chooses the computer fighter's answer to what it is doing now: 2 waits, 3 guards, 4 goes on, 5 counters, 6
 * follows up. */
s32 func_001DC040(Character *character)
{
    MotionState *state = (MotionState *)character->motion;
    f32 phase;
    f32 delay;
    s32 action;
    s32 choice;
    Node *node;
    if (character->is_active <= 0)
        return 2;
    if (character->charge > 0.0f)
        phase = character->charge_time;
    else
        phase = character->idle_time;
    if (*character->buttons != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        delay = 0.0f;
    else {
        const s8 *table = (const s8 *)character->settings;
        delay = (f32)(table[character->level * 20 + 0xDD] * 1000);
    }
    if (!(phase < delay)) {
        action = character->action;
        if (action == 9 || (action == 5 && (character->flags & 0x40)))
            return 4;
        if (action == 15) {
            s32 previous = character->previous_action;
            if ((previous == 5 || previous == 9) &&
                (character->time < (f32)state->threshold || state->active > 0))
                return 4;
        }
    }
    switch (character->action) {
    case 15:
        if (state->selector <= 0 && state->active > 0) {
            for (node = state->first; node != NULL; node = node->next) {
                Info *info = &node->command->info;
                if (info->flags & 1) {
                    s32 type = state->metadata->records[info->index].type;
                    if (type == 2 || type == 3)
                        return 6;
                }
            }
            return 4;
        }
        break;
    case 0:
    case 2:
    case 3:
    case 31:
    case 32:
    case 1:
    case 26:
        if (character->opponent_action > -1) {
            if (character->is_far == 0) {
                if (character->can_counter > 0 && character->combo > 0)
                    return 5;
                if (character->can_guard > 0 && character->combo > 0)
                    return 3;
            }
            if (character->distance < 5.0f)
                return 5;
            if (character->distance < 12.0f)
                return 3;
        } else {
            choice = func_001E9A00(character);
            if (choice == 1)
                return 3;
            if (choice == 2)
                return 5;
        }
        break;
    }
    return 2;
}
