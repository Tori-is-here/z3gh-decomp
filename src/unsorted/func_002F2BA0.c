#include "m2c_prelude.h"

typedef struct Record {
    s16 used;
    s8 version;
    s8 slot;
    u8 unknown_004[0xC];
    u64 blocks[4];
    s32 unknown_030;
    s32 unknown_034;
    s64 unknown_038;
    s16 unknown_040;
    s16 unknown_042;
    s8 names[38][14];

    struct {
        s8 unknown_0;
        s8 unknown_1[7];
        s32 unknown_8;
    } entries[38];

    u8 unknown_420[0x26];
    u8 unknown_446[0x260];
    u8 unknown_6A6[0x4EC];
} Record;

typedef struct Character {
    u8 unknown_0000[0x11E7];
    s8 unknown_11E7;
    u8 unknown_11E8[8];
    u8 unknown_11F0[0x10];
    s32 unknown_1200;
    u8 unknown_1204[0xC];
} Character;

typedef struct Save {
    u8 unknown_00000[0x80];
    u64 blocks[4];
    s32 unknown_000A0;
    u8 unknown_000A4[8];
    s32 unknown_000AC;
    u8 unknown_000B0[8];
    s64 unknown_000B8;
    u8 unknown_000C0[0x90];
    Character characters[38];
    u8 unknown_2AF20[0x3C];
} Save;

extern u8 D_0046A5B0[];
extern void *memcpy(void *, const void *, u32);

static inline Character *get_character(Save *save, s32 index)
{
    return &save->characters[index];
}

/* Copies a memory card record back to the save, if it belongs to another state of the save. */
void func_002F2BA0(Record *record)
{
    Save *save = (Save *)D_0046A5B0;
    s32 i, j;

    if (record->used == 0 || record->blocks[0] != save->blocks[0] || record->blocks[1] != save->blocks[1] ||
        record->blocks[2] != save->blocks[2] || record->blocks[3] != save->blocks[3] ||
        record->unknown_030 != save->unknown_000A0)
        return;
    record->unknown_042 = 0;
    for (i = 0; i < 38; i++) {
        Character *character = get_character(save, i);
        memcpy(character->unknown_11F0, record->names[i], 14);
    }
    for (j = 0; j < 38; j++) {
        Character *character = &save->characters[j];
        character->unknown_11E7 = record->entries[j].unknown_0;
        memcpy(character->unknown_11E8, record->entries[j].unknown_1, 7);
        character->unknown_1200 = record->entries[j].unknown_8;
    }
    memcpy((u8 *)save + 0x2AFE9, record->unknown_446, 0x260);
}
