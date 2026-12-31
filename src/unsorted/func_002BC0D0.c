#include "m2c_prelude.h"

typedef struct Record {
    u8 unknown_00[8];
    u8 cost;
    u8 unknown_09[0x1F];
} Record;

typedef struct Actions {
    s32 values[7];
} Actions;

typedef struct Settings {
    s32 count;
    Actions actions;
} Settings;

typedef struct Slot {
    u8 unknown_00[0x1C];
    s32 character;
    s32 level;
    u8 unknown_24[0x28];
    u8 unknown_4C[0x70];
    Settings settings;
    u8 unknown_DC[0xF0];
} Slot;

typedef struct Mode {
    u8 unknown_00[0x44];
    Slot slots[1];
} Mode;

extern Mode *g_mode_reset_word_004284C8;
extern const s16 D_00422B30[];
extern Record g_character_action_metadata_records[];
extern void *memset(void *, s32, u32);

static inline s32 count_cost(Settings *settings)
{
    s32 total = 0;
    s32 i;

    for (i = 0; i < settings->count; i++) {
        if (i >= 8)
            break;
        total += g_character_action_metadata_records[settings->actions.values[i]].cost & 7;
    }
    return total;
}

/* Gives a player's slot the chosen character with its settings. The level follows from the cost of the
 * actions. */
void func_002BC0D0(s32 number, s32 character, Settings *settings)
{
    Slot *slot;
    Settings *list;
    s32 cost;

    character = D_00422B30[character];
    if (character < 0)
        return;
    slot = &g_mode_reset_word_004284C8->slots[number >> 1];
    if (slot->character != character) {
        slot->character = character;
        memset(slot->unknown_4C, 0, sizeof(slot->unknown_4C));
        list = &slot->settings;
        list->count = settings->count;
        list->actions = settings->actions;
        cost = count_cost(list);
        if (cost < 7)
            slot->level = cost + 1;
        else
            slot->level = 7;
    }
}
