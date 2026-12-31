#include "m2c_prelude.h"

typedef struct Save {
    u8 unknown_00000[0x2AF19];
    u8 item_counts[1];
} Save;

typedef struct Item {
    u8 unknown_00[0xD];
    u8 limit;
    u8 unknown_0E[0x1A];
} Item;

typedef struct Work {
    u8 unknown_00[0x10];
    s32 kind;
    s32 count;
    s32 items[3];
} Work;

extern s32 D_00412030[][3];
extern Save D_0049C020;
extern Item g_character_action_metadata_records[];
extern Work *g_mode_reset_word_0042855C;

static inline s32 can_add(Save *save, s32 item)
{
    if (save->item_counts[item] < g_character_action_metadata_records[item].limit)
        return 1;
    return 0;
}

/* Lists the two prizes that the player can still take, followed by the fixed one. */
void func_003118A0(void)
{
    Work *work = g_mode_reset_word_0042855C;
    Save *save = &D_0049C020;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        s32 item = D_00412030[work->kind][i];

        if (can_add(save, item)) {
            work->items[count] = item;
            count++;
        }
    }
    work->items[count] = D_00412030[work->kind][2];
    work->count = count + 1;
}
