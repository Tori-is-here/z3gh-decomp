#include "m2c_prelude.h"

typedef struct {
    s16 unknown_00;
    s16 kind;
} ComboKind;

typedef struct {
    u8 unknown_00[8];
    s32 count;
    ComboKind *kind;
} ComboEntry;

typedef struct {
    u8 unknown_000[0x1F8];
    ComboEntry entries[32];
    u8 unknown_3F8[4];
    s32 current;
    s32 previous;
} ComboState;

typedef struct {
    u8 unknown_0000[0xCB2];
    u8 state;
    u8 unknown_0CB3[0x6AD];
    ComboState combo;
} Character;

typedef struct {
    s32 best_first;
    s32 first_count;
    s32 best_second;
    s32 second_count;
} ComboRecord;

typedef struct {
    Character *character;
    u8 unknown_04[0x1C];
    ComboRecord record;
} SceneState;

extern SceneState *D_004284E8;

s32 func_002D34B0(void)
{
    ComboRecord *record = &D_004284E8->record;
    Character *character = D_004284E8->character;
    ComboState *combo = &character->combo;

    if (character->state == 1 && combo->previous != combo->current) {
        ComboEntry *entry = &combo->entries[combo->current];

        if (entry->kind->kind == 1 && entry->count > record->best_first) {
            record->best_first = entry->count;
            record->first_count++;
        }
        if (entry->kind->kind == 2 && entry->count > record->best_second) {
            record->best_second = entry->count;
            record->second_count++;
        }
    }
    if (record->first_count > 0 && record->second_count > 0) {
        return 1;
    }
    return 0;
}
