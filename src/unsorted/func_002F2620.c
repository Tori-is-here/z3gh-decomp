#include "m2c_prelude.h"

typedef struct Flags { s8 first; s8 rest[7]; s32 total; } Flags;
typedef struct Values { s16 values[7]; } Values;
typedef struct Save {
    s16 version;
    s8 unknown_02;
    s8 unknown_03;
    u8 unknown_04[0xC];
    u128 name[2];
    s32 unknown_30;
    s64 time;
    s16 level;
    s16 unknown_42;
    Values values[38];
    Flags flags[38];
} Save;
typedef struct Slot { u8 unknown_0000[0x11E7]; s8 first; s8 rest[7]; u8 unknown_11EF; Values values; u8 unknown_11FE[2]; s32 total; u8 unknown_1204[0xC]; } Slot;
typedef struct Roster { u8 unknown_00000[0x80]; Slot slots[38]; u8 unknown_2ACE0[0x39]; u8 marks[0x260]; } Roster;
typedef struct Game { u8 unknown_00[0x80]; u128 name[2]; s32 unknown_A0; u8 unknown_A4[8]; s32 level; u8 unknown_B0[8]; s64 time; u8 unknown_C0[0x2B526]; u8 records[0x4EC]; } Game;
extern Roster D_0049C020;
extern Game D_0046A5B0;
extern void *memcpy(void *, const void *, u32);
void func_002F2620(Save *save)
{
    Game *game = &D_0046A5B0;
    Roster *roster = &D_0049C020;
    s32 i;
    s32 j;

    save->version = 1;
    save->unknown_02 = 1;
    save->unknown_03 = 1;
    save->unknown_42 = 0;
    save->name[0] = D_0046A5B0.name[0];
    save->name[1] = D_0046A5B0.name[1];
    save->unknown_30 = D_0046A5B0.unknown_A0;
    save->time = D_0046A5B0.time;
    save->level = D_0046A5B0.level;
    for (i = 0; i < 38; i++) {
        
        Slot *slot = &roster->slots[i];

        memcpy(&save->values[i], (u8 *)((s32)slot + 0x11F0), 14);
    }
    for (j = 0; j < 38; j++) {
        Slot *slot = &roster->slots[j];

        save->flags[j].first = slot->first;
        memcpy(save->flags[j].rest, slot->rest, 7);
        save->flags[j].total = slot->total;
    }
    memcpy((u8 *)save + 0x446, roster->marks, 0x260);
    memcpy((u8 *)save + 0x6A6, game->records, 0x4EC);
}
