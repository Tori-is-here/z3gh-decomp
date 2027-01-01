#include "common.h"

typedef struct Entry {
    s32 used;
    u8 pad_04[0x14];
} Entry;

typedef struct Table {
    s32 unknown_00;
    s32 count;
    Entry entries[1];
} Table;

extern Table D_003DEB50;

Entry *func_001A37A0(void)
{
    s32 count = D_003DEB50.count;
    Entry *entries = D_003DEB50.entries;
    s32 i;

    for (i = 0; i < count; i++) {
        volatile Entry *entry = &entries[i];
        if (entry->used == 0)
            return (Entry *)entry;
    }
    return 0;
}
