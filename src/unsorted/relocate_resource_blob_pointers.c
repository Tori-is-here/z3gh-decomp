#include "m2c_prelude.h"

typedef struct Entry {
    u8 type;
    u8 unknown_1[3];
    s32 data;
} Entry;
typedef struct Item {
    u8 unknown_00[0xC];
    s32 entries;
} Item;
typedef struct Blob {
    s8 tag;
    u8 unknown_01[3];
    s32 item_count;
    s32 items;
    s32 pointer_count;
    s32 pointers;
    s32 tables[19];
} Blob;

void relocate_resource_blob_pointers(Blob *blob)
{
    s32 *items;
    s32 i;
    s32 j;
    s32 *tables;

    if (blob->tag == 0x21)
        return;
    blob->tag = 0x21;
    items = (s32 *)((s32)blob + blob->items);
    blob->items = (s32)items;
    for (i = 0; i < blob->item_count; i++, items++) {
        Item *item;

        *items += (s32)blob;
        item = *(Item **)items;
        if (item->entries < (s32)blob) {
            Entry *entry;

            item->entries = (s32)((u8 *)blob + item->entries);
            for (entry = (Entry *)item->entries; entry->type != 0; entry++) {
                if (entry->data < (s32)blob)
                    entry->data = (s32)((u8 *)blob + entry->data);
            }
        }
    }
    items = (s32 *)((s32)blob + blob->pointers);
    blob->pointers = (s32)items;
    for (i = 0; i < blob->pointer_count; i++, items++)
        *items += (s32)blob;
    tables = blob->tables;
    for (j = 0; j < 19; j++, tables++)
        *tables += (s32)blob;
}
