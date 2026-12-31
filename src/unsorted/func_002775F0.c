#include "m2c_prelude.h"

typedef struct Item {
    s32 id;
    s32 action;
    s32 value;
    s16 unknown_0C;
    s16 unknown_0E;
    s32 unknown_10;
} Item;

typedef struct Work {
    u8 unknown_00[0x6C];
    s32 item_count;
    u8 unknown_70[0xC];
    Item items[16];
} Work;

typedef struct Action {
    u8 unknown_00[0xA];
    u8 rank;
    u8 unknown_0B[0x1D];
} Action;

extern Work *D_004283A8;
extern Action g_character_action_metadata_records[];

static inline void set_sort_key(Item *entry, s32 index, s32 *keys)
{
    s32 rank;
    if (entry->id == 0x242) {
        keys[index] = index | 0x40000000;
    } else {
        rank = (g_character_action_metadata_records[entry->action].rank & 3) << 28;
        keys[index] = (entry->id & 0x3FF) | (rank | ((((u32)(entry->value / 100)) & 0x7FFFF) << 10));
    }
}

static inline void clear_item(Item *items, s32 index)
{
    items[index].id = 0;
    items[index].action = 0;
}

void func_002775F0(void)
{
    s32 i;
    Item item;
    s32 key;
    s32 lowest;
    Item *entry;
    s32 j;
    s32 keys[16];
    s32 count = 0;
    entry = D_004283A8->items;
    count = count;
    for (i = 15; i >= 0; i--) {
        if (entry[i].action == 0) {
            for (j = i; j < 15; j++) {
                entry[j].id = entry[j + 1].id;
                entry[j].action = entry[j + 1].action;
                entry[j].value = entry[j + 1].value;
                entry[j].unknown_0C = entry[j + 1].unknown_0C;
                entry[j].unknown_0E = entry[j + 1].unknown_0E;
                entry[j].unknown_10 = entry[j + 1].unknown_10;
            }

            clear_item(entry, j);
        } else {
            count++;
        }
    }

    D_004283A8->item_count = count;
    entry = D_004283A8->items;
    for (i = 0; i < count; i++, entry++) {
        set_sort_key(entry, i, keys);
    }

    entry = D_004283A8->items;
    for (i = 0; i < count - 1; i++) {
        lowest = i;
        key = keys[i];
        for (j = i + 1; j < count; j++) {
            if (keys[j] < key) {
                lowest = j;
                key = keys[j];
            }
        }

        if (lowest != i) {
            item.id = entry[i].id;
            item.action = entry[i].action;
            item.value = entry[i].value;
            item.unknown_0C = entry[i].unknown_0C;
            item.unknown_0E = entry[i].unknown_0E;
            item.unknown_10 = entry[i].unknown_10;
            entry[i].id = entry[lowest].id;
            entry[i].action = entry[lowest].action;
            entry[i].value = entry[lowest].value;
            entry[i].unknown_0C = entry[lowest].unknown_0C;
            entry[i].unknown_0E = entry[lowest].unknown_0E;
            entry[i].unknown_10 = entry[lowest].unknown_10;
            entry[lowest].id = item.id;
            entry[lowest].action = item.action;
            entry[lowest].value = item.value;
            entry[lowest].unknown_0C = item.unknown_0C;
            entry[lowest].unknown_0E = item.unknown_0E;
            entry[lowest].unknown_10 = item.unknown_10;
            key = keys[i];
            keys[i] = keys[lowest];
            keys[lowest] = key;
        }
    }
}
