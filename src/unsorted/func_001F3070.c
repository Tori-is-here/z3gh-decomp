#include "m2c_prelude.h"

typedef struct Action {
    u64 mask;
    u8 cost;
    u8 unknown_09[0x1F];
} Action;

typedef struct Character {
    u8 unknown_0000[0x11A0];
    s32 multipliers[8];
    u8 unknown_11C0[0x30];
    s8 unknown_11F0[14];
    u8 unknown_11FE[0x12];
} Character;

typedef struct State {
    u8 unknown_00000[0xAB];
    s8 unknown_000AB;
    u8 unknown_000AC[0x24];
    u8 unknown_000D0[0x80];
    Character characters[38];
    u8 unknown_2AFB0[0x39];
    s8 is_owned[0x253];
    u8 unknown_2B23C[0x16];
    s16 slots[38][7];
    u8 unknown_2B466[0x66C];
} State;

extern Action g_character_action_metadata_records[];
extern void func_002EB110(State *);
extern void *memset(void *, s32, u32);
extern void rebuild_input_state_from_snapshot(State *, void *);

/* Gives an action to its character when only one can use it and there is room. */
static inline void add_action(State *state, s16 number)
{
    u32 slot = 0xFFFFFFFF;
    u64 mask;
    s32 i;
    s32 room;
    s16 *entry;

    for (i = 0, mask = g_character_action_metadata_records[number].mask; mask != 0; mask >>= 1, i++) {
        if (mask & 1) {
            if (slot != 0xFFFFFFFF) {
                slot = -1;
                break;
            }
            slot = i;
        }
    }
    if (slot != 0xFFFFFFFF) {
        entry = state->slots[slot];
        room = 7 - (g_character_action_metadata_records[number].cost & 7);
        for (i = 0; i < 7; i++, entry++) {
            if (*entry == -1) {
                *entry = number;
                break;
            }
            room -= g_character_action_metadata_records[*entry].cost & 7;
            if (room < 0)
                break;
        }
    }
}

void func_001F3070(State *state)
{
    s16 numbers[17] = {457, 459, 467, 468, 469, 470, 475, 476, 517, 518, 519, 521, 522, 496, 512, 508, -1};
    s16 *number;
    s32 i;

    memset(state->slots, 0xFF, sizeof(state->slots));
    func_002EB110(state);
    memset(state->unknown_000D0, 0, 0x2B180);
    for (i = 0; i < 38; i++) {
        state->characters[i].multipliers[0] = 0x10000;
        state->characters[i].multipliers[1] = 0x10000;
        state->characters[i].multipliers[2] = 0x10000;
        state->characters[i].multipliers[3] = 0x10000;
        state->characters[i].multipliers[4] = 0x10000;
        state->characters[i].multipliers[5] = 0x10000;
        state->characters[i].multipliers[6] = 0x10000;
        state->characters[i].multipliers[7] = 0x10000;
        memset(state->characters[i].unknown_11F0, 0xFF, sizeof(state->characters[i].unknown_11F0));
    }
    memset(state->unknown_2B466, 0, sizeof(state->unknown_2B466));
    state->unknown_000AB = 0;
    memset(state->is_owned, 0, sizeof(state->is_owned));
    for (number = numbers; *number != -1; number++) {
        state->is_owned[*number] = 1;
        add_action(state, *number);
    }
    rebuild_input_state_from_snapshot(state, state->is_owned);
}
