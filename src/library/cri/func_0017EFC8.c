#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    u8 pad_04[0xD0];
} Entry;

typedef struct Table {
    u8 pad_00[0xC];
    s32 count;
    Entry entries[1];
} Table;

extern Table *D_003DCC38;

Entry *func_0017EFC8(void)
{
    s32 i;
    Table *table = D_003DCC38;
    s32 count = table->count;
    Entry *entries = table->entries;

    for (i = 0; i < count; i++)
        if (entries[i].unknown_00 == 1)
            return &entries[i];
    return NULL;
}
