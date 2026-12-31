#include "m2c_prelude.h"

typedef struct Selection {
    s8 character;
    s8 character_copy;
    s8 costume;
    s8 unknown_03;
    s8 level;
    s8 stats[7];
    s32 stage;
    s32 unknown_10;
    void *unknown_14;
    s32 capsules[7];
} Selection;

typedef struct Source {
    u8 unknown_000[0xBA0];
    s8 character;
    s8 costume;
    u8 unknown_BA2[2];
    u8 level;
    s8 stats[7];
    s32 stage;
    s16 unknown_BB0;
    s16 capsules[7];
} Source;

extern u8 D_00578840[];
extern u8 D_004C71A0[];
extern void func_002C7EB0(s32, s32, s32);
extern void func_002C56F0(Selection *, s32);

void func_00312E00(void)
{
    Source *source = (Source *)D_00578840;
    Selection selection;
    s32 i;

    selection.character_copy = source->character;
    selection.costume = source->costume;
    selection.unknown_03 = 0;
    selection.level = source->level;
    selection.stats[0] = source->stats[0];
    selection.stats[1] = source->stats[1];
    selection.stats[2] = source->stats[2];
    selection.stats[3] = source->stats[3];
    selection.stats[4] = source->stats[4];
    selection.stats[5] = source->stats[5];
    selection.stats[6] = source->stats[6];
    selection.stage = source->stage;
    selection.character = selection.character_copy;
    selection.unknown_10 = 0;
    selection.unknown_14 = D_004C71A0;
    for (i = 0; i < 7; i++)
        selection.capsules[i] = source->capsules[i];
    func_002C7EB0(selection.character_copy, selection.unknown_03, 1);
    func_002C56F0(&selection, 1);
}
