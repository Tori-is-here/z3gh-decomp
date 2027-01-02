#include "m2c_prelude.h"

/* Ids from here on select an animation in the opponent's banks. */
#define OPPONENT_ID 0x10000

typedef struct Sequence {
    s16 first;
    s16 kind;
    u8 unknown_04[0x14];
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
} Sequence;

typedef struct Bank {
    u8 unknown_00[0x10];
    s32 count;
    Sequence **records;
} Bank;

typedef struct Character {
    u8 unknown_0000[0x910];
    Bank *banks[3];
    u8 unknown_091C[0xA38];
    struct Character *opponent;
    u8 unknown_1358[0xCA1];
    s8 is_mirrored;
} Character;

typedef struct State {
    u8 unknown_000[0x2C0];
    Bank *banks[3];
    u8 unknown_2CC[0x1A8];
    Bank *bank;
    u8 unknown_478[0xA8];
    s32 id;
    Sequence *sequence;
    u8 unknown_528[0x40];
    Character *character;
    u8 unknown_56C[0x98];
    s32 packed;
    u8 unknown_608[0x1C];
    s32 unknown_624;
    u8 unknown_628[4];
    s32 unknown_62C;
    u8 unknown_630[4];
    s32 kind;
    s32 unknown_638;
} State;

typedef struct RenderData {
    u8 unknown_000[0x824];
    Bank *bank;
} RenderData;

extern RenderData *g_render_data_base;

void select_character_animation_sequence(State *state)
{
    s32 id = state->id;
    RenderData *data = g_render_data_base;
    Character *character = state->character;
    Bank *bank;
    Sequence *sequence = NULL;
    s32 i;
    s32 kind;

    if (id < OPPONENT_ID) {
        for (i = 0; i < 3; i++) {
            bank = state->banks[i];
            if (bank != NULL && id < bank->count) {
                sequence = bank->records[id];
                if (sequence != NULL)
                    break;
            }
        }
        if (sequence == NULL) {
            state->id = 0;
            if (character->is_mirrored)
                state->id += 0x100;
            bank = data->bank;
            sequence = bank->records[state->id];
        }
        state->packed = ((sequence->kind + 1) << 16) | sequence->first;
        state->kind = sequence->kind + 1;
    } else {
        s32 j;
        for (j = 0; j < 3; j++) {
            bank = character->opponent->banks[j];
            if (bank != NULL && id - OPPONENT_ID < bank->count) {
                /* The offset has to be scaled in a statement of its own to match. */
                u32 offset = id;
                offset *= sizeof(Sequence *);
                sequence = ((Sequence **)(offset + (u32)bank->records))[-OPPONENT_ID];
                if (sequence != NULL)
                    break;
            }
        }
        if (sequence == NULL) {
            state->id = 0;
            if (character->is_mirrored)
                state->id += 0x100;
            bank = data->bank;
            sequence = bank->records[state->id];
        }
        kind = sequence->kind;
        switch (kind) {
        case 3:
            kind = 8;
            break;
        case 5:
            kind = 10;
            break;
        }
        kind++;
        state->packed = (kind << 16) | sequence->first;
        state->kind = kind;
    }
    state->bank = bank;
    state->sequence = sequence;
    state->unknown_624 = sequence->unknown_18;
    state->unknown_62C = sequence->unknown_1C;
    state->unknown_638 = sequence->unknown_20;
}
