#include "m2c_prelude.h"

typedef struct Selection {
    s32 count;
    s32 actions[7];
} Selection;

typedef struct Action {
    u8 unknown_00[0xB];
    u8 categories;
    u8 unknown_0C[0x1C];
} Action;

extern Action g_character_action_metadata_records[];

void func_00272000(Selection *selection, s32 categories)
{
    s32 j;
    s32 kept[7] = {-1, -1, -1, -1, -1, -1, -1};
    s32 count = 0;
    s32 i;

    for (i = 0; i < 7; i++) {
        if (selection->actions[i] > 0) {
            kept[count] = selection->actions[i];
            count++;
        }
    }
    for (i = 0; i < count; i++)
        selection->actions[i] = kept[i];
    for (i = count; i < 7; i++)
        selection->actions[i] = -1;
    selection->count = count;
    categories &= 0xF0;
    for (i = 0; i < count; i++)
        selection->actions[i] &= 0xFFF;
    if (categories == 0xF0)
        return;
    for (i = 0; i < count; i++) {
        if (!(g_character_action_metadata_records[selection->actions[i]].categories & categories)) {
            selection->actions[i] = -1;
            selection->count--;
        }
    }
    for (i = 6; i >= 0; i--) {
        if (selection->actions[i] == -1) {
            for (j = i; j < 5; j++)
                selection->actions[j] = selection->actions[j + 1];
            selection->actions[6] = -1;
        }
    }
}
